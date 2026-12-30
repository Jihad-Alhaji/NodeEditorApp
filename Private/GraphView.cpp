#include "GraphView.h"
#include"ArcApp.h"
#include<ArcRx/ImageManager.h>
#include<ArcLog/LogSystem.h>
#include<Hash.h>
#include<chrono>
#include <algorithm>
#include <tuple>
#include <charconv>
#include <cmath>
#include <set>
#include "NodeEditorRegistery.h"
#include "BlueprintGraph.h"
#include "Theme.h"

namespace NodeEditor
{

// Helper: Cubic bezier calculation (since ImBezierCubicCalc is internal)
static ImVec2 ImBezierCubicCalc(const ImVec2& p1, const ImVec2& p2, const ImVec2& p3, const ImVec2& p4, float t)
{
    float u = 1.0f - t;
    float w1 = u * u * u;
    float w2 = 3.0f * u * u * t;
    float w3 = 3.0f * u * t * t;
    float w4 = t * t * t;
    return ImVec2(
        w1 * p1.x + w2 * p2.x + w3 * p3.x + w4 * p4.x,
        w1 * p1.y + w2 * p2.y + w3 * p3.y + w4 * p4.y
    );
}

    GraphView::DocumentArchive GraphView::SaveDocument(const std::string& graphType) const
    {
        const auto& typeKey = DocumentGraphType.empty() ? graphType : DocumentGraphType;
        auto nodes = GetNodes();
        std::sort(nodes.begin(), nodes.end(), [](const auto& a, const auto& b) { return a->DocumentId < b->DocumentId; });
        nlohmann::json doc = {{"schema_version",1},{"graph_type",typeKey},{"next_node_id",std::to_string(NextDocumentNodeId)},{"nodes",nlohmann::json::array()},{"connections",nlohmann::json::array()}};
        for (const auto& node : nodes)
        {
            const auto type = NodeEditorRegistery::GetChecked().GetNodeTypeKey(typeKey,node.get());
            if (type.empty() || !std::isfinite(node->GraphPos.x) || !std::isfinite(node->GraphPos.y))
                throw std::runtime_error("Cannot save node with an unregistered type or non-finite position.");
            std::set<std::string> pinKeys;
            for (const auto* pins : { &node->Inputs, &node->Outputs }) for (const auto& pin : *pins)
                if (!pin || pin->PinKey.empty() || !pinKeys.insert(pin->PinKey).second)
                    throw std::runtime_error("Cannot save node with missing or duplicate PinKey metadata.");
            doc["nodes"].push_back({ { "id",std::to_string(node->DocumentId) },{ "type",type },{ "position",{ { "x",node->GraphPos.x },{ "y",node->GraphPos.y } } },{ "properties",node->SaveProperties() },{ "pins",node->SavePins() } });
        }
        struct Link { uint64_t a,b; std::string x,y; };
        std::vector<Link> links;
        for (const auto& c : GetConnections())
        {
            auto f=c->From.lock(), t=c->To.lock(); auto fn=f?f->ParentNode.lock():nullptr, tn=t?t->ParentNode.lock():nullptr;
            if (f&&t&&fn&&tn) links.push_back({fn->DocumentId,tn->DocumentId,f->PinKey,t->PinKey});
        }
        std::sort(links.begin(),links.end(),[](const auto& a,const auto& b){return std::tie(a.a,a.x,a.b,a.y)<std::tie(b.a,b.x,b.b,b.y);});
        for (const auto& l:links) doc["connections"].push_back({{"from",{{"node_id",std::to_string(l.a)},{"pin_key",l.x}}},{"to",{{"node_id",std::to_string(l.b)},{"pin_key",l.y}}}});
        return doc;
    }

    bool GraphView::LoadDocument(  const DocumentArchive& doc,    const std::string& graphType,   std::string& diagnostic)
    {
        using Json = nlohmann::json;

        const auto& typeKey = DocumentGraphType.empty() ? graphType : DocumentGraphType;
        auto fail = [&diagnostic](const std::string& message)
        {
            diagnostic = message;
            return false;
        };

        auto requireFields = [](const Json& value, const std::string& path,
            std::initializer_list<const char*> fields,
            std::string& error)
        {
            for (const char* field : fields)
            {
                if (!value.contains(field))
                {
                    error = path + "." + field + ": required field missing";
                    return false;
                }
            }
            return true;
        };

        auto parseId = [](const Json& value, uint64_t& id)
        {
            if (!value.is_string())
                return false;

            const auto text = value.get<std::string>();
            if (text.empty() || text.front() == '0' ||
                !std::all_of(text.begin(), text.end(),
                    [](char c) { return c >= '0' && c <= '9'; }))
            {
                return false;
            }

            const auto result =
                std::from_chars(text.data(), text.data() + text.size(), id);
            return result.ec == std::errc{} &&
                result.ptr == text.data() + text.size() &&
                id > 0;
        };

        try
        {
            if (!doc.is_object())
                return fail("$: expected object");

            std::string error;
            if (!requireFields(doc, "$", { "schema_version", "graph_type", "next_node_id","nodes", "connections" }, error))
            {
                return fail(error);
            }

            if (!doc["schema_version"].is_number_integer() ||
                doc["schema_version"].get<int>() != 1)
            {
                return fail("$.schema_version: unsupported version (expected 1)");
            }

            if (!doc["graph_type"].is_string() ||
                doc["graph_type"].get<std::string>() != typeKey)
            {
                return fail("$.graph_type: does not match active graph");
            }

            auto& registry = NodeEditorRegistery::GetChecked();
            if (!registry.HasGraphFactory(typeKey))
                return fail("$.graph_type: unregistered graph type");

            uint64_t nextId = 0;
            if (!parseId(doc["next_node_id"], nextId))
                return fail("$.next_node_id: expected canonical positive decimal string");

            if (!doc["nodes"].is_array() || !doc["connections"].is_array())
                return fail("$.nodes and $.connections must be arrays");

            std::unordered_map<uint64_t, std::shared_ptr<GraphNode>> nodesById;
            std::vector<std::shared_ptr<GraphNode>> stagedNodes;
            uint64_t maxId = 0;

            for (size_t i = 0; i < doc["nodes"].size(); ++i)
            {
                const auto& nodeJson = doc["nodes"][i];
                const auto path = "$.nodes[" + std::to_string(i) + "]";

                if (!nodeJson.is_object())
                    return fail(path + ": expected object");

                if (!requireFields(nodeJson, path,
                    { "id", "type", "position", "properties", "pins" },
                    error))
                {
                    return fail(error);
                }

                uint64_t id = 0;
                if (!parseId(nodeJson["id"], id))
                    return fail(path + ".id: invalid positive decimal string");

                if (nodesById.count(id))
                    return fail(path + ".id: duplicate ID");

                if (!nodeJson["type"].is_string())
                    return fail(path + ".type: expected string");

                const auto nodeType = nodeJson["type"].get<std::string>();
                if (!registry.HasNodeFactory(typeKey, nodeType))
                    return fail(path + ".type: unregistered node type '" + nodeType + "'");

                auto node = registry.SpawnNode(typeKey, nodeType);
                if (!node)
                    return fail(path + ".type: factory failed");

                const auto& position = nodeJson["position"];
                if (!position.is_object() || !position.contains("x") ||
                    !position.contains("y") || !position["x"].is_number() ||
                    !position["y"].is_number())
                {
                    return fail(path + ".position: expected numeric x and y");
                }

                const float x = position["x"].get<float>();
                const float y = position["y"].get<float>();
                if (!std::isfinite(x) || !std::isfinite(y))
                    return fail(path + ".position: coordinates must be finite");

                if (!node->LoadProperties(nodeJson["properties"], error))
                    return fail(path + ".properties: " + error);

                node->DocumentId = id;
                node->TypeKey = nodeType;
                node->GraphPos = { x, y };

                if (!node->LoadPins(nodeJson["pins"], error))
                    return fail(path + ".pins: " + error);

                nodesById.emplace(id, node);
                stagedNodes.push_back(std::move(node));
                maxId = std::max(maxId, id);
            }

            if (nextId <= maxId)
                return fail("$.next_node_id: must exceed all node IDs");

            struct StagedLink
            {
                uint64_t fromId;
                uint64_t toId;
                std::string fromKey;
                std::string toKey;
            };

            std::vector<StagedLink> stagedLinks;
            std::set<std::tuple<uint64_t, std::string, uint64_t, std::string>> uniqueLinks;
            std::unordered_map<GraphPin*, size_t> connectionCounts;

            auto resolveEndpoint =
                [&](const Json& endpoint, const std::string& path, const char* direction,
                    uint64_t& nodeId, std::shared_ptr<GraphNode>& owner,
                    std::shared_ptr<GraphPin>& resolvedPin) -> std::string
            {
                if (!endpoint.is_object() ||
                    !endpoint.contains("node_id") ||
                    !endpoint.contains("pin_key"))
                {
                    return path + ": malformed endpoint (requires node_id and pin_key)";
                }

                if (!parseId(endpoint["node_id"], nodeId))
                    return path + ".node_id: invalid ID";

                const auto node = nodesById.find(nodeId);
                if (node == nodesById.end())
                    return path + ".node_id: missing node";

                if (!endpoint["pin_key"].is_string())
                    return path + ".pin_key: expected string";

                if (endpoint.contains("direction") &&
                    (!endpoint["direction"].is_string() ||
                        endpoint["direction"].get<std::string>() != direction))
                {
                    return path + ".direction: unexpected direction";
                }

                owner = node->second;
                auto& pins = std::string(direction) == "input"
                    ? owner->Inputs
                    : owner->Outputs;

                const auto key = endpoint["pin_key"].get<std::string>();
                const auto pin = std::find_if(pins.begin(), pins.end(),
                    [&](const auto& candidate)
                {
                    return candidate && candidate->PinKey == key;
                });

                if (pin == pins.end())
                    return path + ".pin_key: unknown pin for endpoint slot '" +
                    direction + "'";

                resolvedPin = *pin;
                return {};
            };

            for (size_t i = 0; i < doc["connections"].size(); ++i)
            {
                const auto& connectionJson = doc["connections"][i];
                const auto path = "$.connections[" + std::to_string(i) + "]";

                if (!connectionJson.is_object() ||
                    !connectionJson.contains("from") ||
                    !connectionJson.contains("to"))
                {
                    return fail(path + ": requires from and to");
                }

                uint64_t fromId = 0;
                uint64_t toId = 0;
                std::shared_ptr<GraphNode> fromNode;
                std::shared_ptr<GraphNode> toNode;
                std::shared_ptr<GraphPin> fromPin;
                std::shared_ptr<GraphPin> toPin;

                auto endpointError = resolveEndpoint(
                    connectionJson["from"], path + ".from", "output",
                    fromId, fromNode, fromPin);
                if (!endpointError.empty())
                    return fail(endpointError);

                endpointError = resolveEndpoint(
                    connectionJson["to"], path + ".to", "input",
                    toId, toNode, toPin);
                if (!endpointError.empty())
                    return fail(endpointError);

                if (fromNode == toNode)
                    return fail(path + ": self link");

                if (!fromPin->AllowConnectionWith(toPin) ||
                    !toPin->AllowConnectionWith(fromPin))
                {
                    return fail(path + ": pin compatibility rejected link");
                }

                const auto linkKey =
                    std::make_tuple(fromId, fromPin->PinKey, toId, toPin->PinKey);
                if (!uniqueLinks.insert(linkKey).second)
                    return fail(path + ": duplicate link");

                if (!fromPin->AllowMultipleConnections() &&
                    ++connectionCounts[fromPin.get()] > 1)
                {
                    return fail(path + ": pin cardinality rejected link");
                }

                if (!toPin->AllowMultipleConnections() &&
                    ++connectionCounts[toPin.get()] > 1)
                {
                    return fail(path + ": pin cardinality rejected link");
                }

                stagedLinks.push_back(
                    { fromId, toId, fromPin->PinKey, toPin->PinKey });
            }

            ReplaceContents(std::move(stagedNodes), {}, nextId);

            auto findPin = [&](uint64_t id, const std::string& key, bool output)
            {
                const auto node = nodesById.find(id);
                if (node == nodesById.end())
                    return std::shared_ptr<GraphPin>{};

                const auto& pins = output ? node->second->Outputs : node->second->Inputs;
                const auto pin = std::find_if(pins.begin(), pins.end(),
                    [&](const auto& candidate)
                {
                    return candidate && candidate->PinKey == key;
                });

                return pin == pins.end() ? std::shared_ptr<GraphPin>{} : *pin;
            };

            for (const auto& link : stagedLinks)
            {
                auto from = findPin(link.fromId, link.fromKey, true);
                auto to = findPin(link.toId, link.toKey, false);

                auto connection = std::make_shared<GraphConnection>(from, to);
                if (Connections.count(connection->ConnectionId))
                    return fail("$.connections: generated connection ID collision");

                connection->Connect();
                Connections[connection->ConnectionId] = std::move(connection);
            }

            DocumentGraphType = typeKey;
            diagnostic.clear();
            return true;
        }
        catch (const std::exception& e)
        {
            return fail(std::string("$: invalid document: ") + e.what());
        }
    }

    GraphView::GraphView() :Widget("GraphView")
    {
        auto* app = ARC::App::ArcApp::GetInstance();
        Tex_BG = Graphics::ResourceTexManager::GetOrCreate(app->GetResourcesDir() + "Textures/grid.png");

        Position = { 0, 0 };
        Size = { 800, 600 };
        ScrollOffset = { 0, 0 };
        Zoom = 1.f;
        ZoomRange = { 0.6f, 1.8f };
        BGTextureTileing = 4;
        bTickAllowed = true;
    }

    bool GraphView::Load(const DocumentArchive& archive)
    {
        if (DocumentGraphType.empty()) { PersistenceDiagnostic = "Graph type is not registered with a stable factory key."; return false; }
        return LoadDocument(archive, DocumentGraphType, PersistenceDiagnostic);
    }

    void GraphView::Save(DocumentArchive& archive)
    {
        if (DocumentGraphType.empty()) { PersistenceDiagnostic = "Graph type is not registered with a stable factory key."; return; }
        try { archive = SaveDocument(DocumentGraphType); PersistenceDiagnostic.clear(); }
        catch (const std::exception& e) { PersistenceDiagnostic = e.what(); }
    }

    void GraphView::AddNode(std::shared_ptr<GraphNode> node)
    {
        if (!node)
        {
            return;
        }

        node->NodeId = std::chrono::duration_cast<std::chrono::milliseconds>( std::chrono::system_clock::now().time_since_epoch() ).count();
        hash_combine(node->NodeId, ++NodeIdCounter);
        if (node->DocumentId == 0) node->DocumentId = NextDocumentNodeId++;
        else NextDocumentNodeId = std::max(NextDocumentNodeId, node->DocumentId + 1);

        Nodes[node->NodeId] = node;
        AddChild(node); 
    }

    std::vector<std::shared_ptr<GraphNode>> GraphView::GetNodes() const
    {
        std::vector<std::shared_ptr<GraphNode>> result;
        for (const auto& entry : Nodes) result.push_back(entry.second);
        return result;
    }

    std::vector<std::shared_ptr<GraphConnection>> GraphView::GetConnections() const
    {
        std::vector<std::shared_ptr<GraphConnection>> result;
        for (const auto& entry : Connections) result.push_back(entry.second);
        return result;
    }

    void GraphView::ReplaceContents(std::vector<std::shared_ptr<GraphNode>> nodes, std::vector<std::shared_ptr<GraphConnection>> connections, uint64_t nextId)
    {
        while (!Connections.empty()) RemoveConnection(Connections.begin()->first);
        Connections.clear();
        Nodes.clear();
        Children.clear();
        NodeIdCounter = 0;
        NextDocumentNodeId = 1;
        for (auto& node : nodes) AddNode(std::move(node));
        for (auto& connection : connections)
        {
            if (!connection) continue;
            auto from = connection->From.lock(); auto to = connection->To.lock();
            if (!from || !to) continue;
            connection = std::make_shared<GraphConnection>(from, to);
            connection->Connect();
            Connections[connection->ConnectionId] = connection;
        }
        NextDocumentNodeId = nextId;
    }

    void GraphView::RemoveNode(size_t id)
    {
        auto n = Nodes.find(id);
        if (n != Nodes.end())
        {
            n->second->DisconnectAll();
            PushEvent({ [this,id] {
                Nodes.erase(id); 
            } });
        }
    }

    void GraphView::AddConnection(std::shared_ptr<GraphConnection>&& conn)
    {
        if (!conn)
        {
            return;
        }
        // basic connection rules
		auto f = conn->From.lock();
		auto t = conn->To.lock();

		//check if pins are valid and not the same pin
		if (!f || !t)
		{
			return;
		}
		
		//prevent connecting pins on the same node
		if (f->ParentNode.lock() == t->ParentNode.lock())
		{
			return;
		}

		//respect pin connection rules
        if (!f->AllowMultipleConnections() && f->IsConnected())
        {
            return;
        }

		if (!t->AllowMultipleConnections() && t->IsConnected())
		{
			return;
		}

		//respect pin connection rules
		if (!f->AllowConnectionWith(t) || !t->AllowConnectionWith(f))
		{
			return;
		}

        conn->Connect();
        Connections[conn->ConnectionId] = std::move(conn);
    }

    void GraphView::RemoveConnection(size_t connId)
    {
        auto iter = Connections.find(connId);
        if (iter == Connections.end())
        {
            return;
        }

        iter->second->Disconnect();
        Connections.erase(iter);
    }

    ImVec2 GraphView::ScreenToGraph(const ImVec2& screenPos) const
    {
        return (screenPos - AbsoluteRect.Min) / Zoom - ScrollOffset;
    }

    ImVec2 GraphView::GraphToScreen(const ImVec2& graphPos) const
    {
        return (graphPos + ScrollOffset) * Zoom + AbsoluteRect.Min;
    }

    ImVec2 GraphView::GetCanvasOrigin() const
    {
        return GraphToScreen({ 0.f,0.f });
    }

    void GraphView::Draw()
    {
        //handle context menu
       
        ImGui::PushID(this);
       
        ImGui::SetCursorScreenPos(AbsoluteRect.Min + Position);
        if (!ImGui::BeginChild("GraphView", Size, ImGuiChildFlags_FrameStyle, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
        {
            ImGui::PopID();
            return;
        }

        DrawBackgroundGrid();
        DrawConnections();
        DrawNodes();

        if (ImGui::BeginPopupContextWindow("GraphCtxMenu",ImGuiPopupFlags_NoOpenOverExistingPopup | ImGuiPopupFlags_MouseButtonDefault_))
        {
            DrawContextMenu();
            ImGui::EndPopup();
        }
        ImGui::EndChild();
       
        ImGui::PopID();
       
       
    }

    void GraphView::Tick(double dt)
    {
        //dispatch pending events
        mEventDispatcher.DispatchEvents(dt);
        Widget::Tick(dt);
    }

    void GraphView::DrawContextMenu()
    {
       //here add graph specific commands
    }

    void GraphView::DrawNodes()
    {
        // nodes draw themselves; ensure nodes' Draw() called in order (topmost last if you want top Z)
        for (auto& [id,n] : Nodes)
        {
            if (n->IsVisible())
                n->Draw();
        }
    }

    void GraphView::DrawConnections()
    {
        for (const auto& [id, conn] : Connections)
        {
            DrawConnection(*conn);
        }
    }

    void GraphView::DrawConnection(const GraphConnection& conn)
    {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        auto fromPin = conn.From.lock();
        auto toPin = conn.To.lock();
        if (!fromPin || !toPin) return;

        const auto& theme = Theme::Get();
        const auto& colors = theme.GetColors();

        // Get pin positions (center of pin circles)
        ImVec2 p1 = fromPin->GetAbsoluteRect().Center();
        ImVec2 p2 = toPin->GetAbsoluteRect().Center();

        // Determine connection type from pin data type
        std::string pinType = fromPin->PinDataType;
        if (pinType.empty() && toPin->PinDataType.size() > 0)
            pinType = toPin->PinDataType;

        ImVec4 connectionColor = theme.GetPinColor(pinType);
        bool isFlow = (pinType == "flow" || pinType == "exec" || pinType == "execution");

        // Calculate control points for bezier curve
        // Horizontal offset based on node spacing
        float horizontalOffset = 80.0f * Zoom;
        horizontalOffset = std::clamp(horizontalOffset, 40.0f, 200.0f);

        ImVec2 c1, c2;
        if (fromPin->Type == EPinType::Output)
        {
            // Output -> Input: curve goes right then left
            c1 = ImVec2(p1.x + horizontalOffset, p1.y);
            c2 = ImVec2(p2.x - horizontalOffset, p2.y);
        }
        else
        {
            // Input -> Output (shouldn't happen normally, but handle it)
            c1 = ImVec2(p1.x - horizontalOffset, p1.y);
            c2 = ImVec2(p2.x + horizontalOffset, p2.y);
        }

        // Line width based on zoom and connection type
        float baseWidth = isFlow ? Theme::Connection_FlowWidth : Theme::Connection_DataWidth;
        float lineWidth = baseWidth / Zoom;
        lineWidth = std::clamp(lineWidth, 1.5f, 5.0f);

        // Draw connection with theme color
        ImU32 lineColor = Theme::ToU32(connectionColor);
        dl->AddBezierCubic(p1, c1, c2, p2, lineColor, lineWidth);

        // Draw flow animation for flow connections
        if (isFlow)
        {
            // Use the from pin's flow dash offset for animation
            float dashOffset = fromPin->GetFlowDashOffset();
            float dashLength = 20.0f / Zoom;
            float gapLength = 15.0f / Zoom;
            float totalLength = dashLength + gapLength;

            // Calculate bezier length approximation for dash positioning
            // We'll draw multiple dash segments along the curve
            int numSegments = 32;
            float t = 0.0f;
            ImVec2 prevPoint = p1;

            for (int i = 1; i <= numSegments; ++i)
            {
                float tNext = (float)i / numSegments;
                ImVec2 currPoint = ImBezierCubicCalc(p1, c1, c2, p2, tNext);

                float dx = currPoint.x - prevPoint.x;
                float dy = currPoint.y - prevPoint.y;
                float segmentLen = sqrtf(dx * dx + dy * dy);
                t += segmentLen;

                // Draw dash if in dash phase
                float phase = fmodf(t + dashOffset * 100.0f, totalLength * 10.0f) / 10.0f;
                if (phase < dashLength)
                {
                    // Draw a brighter segment
                    ImU32 dashColor = Theme::ToU32(colors.Text_Inverse, 0.8f);
                    dl->AddLine(prevPoint, currPoint, dashColor, lineWidth * 1.5f);
                }

                prevPoint = currPoint;
            }
        }

        // Draw arrowhead for flow connections (on the target pin side)
        if (isFlow)
        {
            // Calculate direction at end of curve
            float t = 0.95f;
            ImVec2 endPoint = ImBezierCubicCalc(p1, c1, c2, p2, t);
            ImVec2 prevPoint = ImBezierCubicCalc(p1, c1, c2, p2, t - 0.01f);

            float dx = endPoint.x - prevPoint.x;
            float dy = endPoint.y - prevPoint.y;
            float len = sqrtf(dx * dx + dy * dy);
            if (len > 0.001f)
            {
                ImVec2 dir = ImVec2(dx / len, dy / len);

                float arrowSize = 10.0f / Zoom;
                ImVec2 perp = ImVec2(-dir.y, dir.x);

                ImVec2 arrowP1 = endPoint - dir * arrowSize + perp * arrowSize * 0.5f;
                ImVec2 arrowP2 = endPoint - dir * arrowSize - perp * arrowSize * 0.5f;

                ImU32 arrowColor = Theme::ToU32(connectionColor);
                dl->AddTriangleFilled(endPoint, arrowP1, arrowP2, arrowColor);
            }
        }
    }

    void GraphView::DrawBackgroundGrid()
    {
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        const auto& theme = Theme::Get();
        const auto& colors = theme.GetColors();

        // Draw solid background
        drawList->AddRectFilled(AbsoluteRect.Min, AbsoluteRect.Max, Theme::ToU32(colors.BG_Primary));

        // Calculate grid parameters
        float gridSize = 64.0f * Zoom;  // Base grid size scaled by zoom
        float majorGridSize = gridSize * 5.0f;  // Major grid every 5 cells

        // Convert scroll offset to graph space
        ImVec2 graphOrigin = ScreenToGraph(ImVec2(0, 0));

        // Calculate visible range in graph coordinates
        ImVec2 viewMin = ScreenToGraph(AbsoluteRect.Min);
        ImVec2 viewMax = ScreenToGraph(AbsoluteRect.Max);

        // Draw minor grid lines
        ImU32 minorColor = Theme::ToU32(colors.Grid_Minor);
        float lineThicknessMinor = 1.0f / Zoom;

        // Vertical minor lines
        float startX = floorf(viewMin.x / gridSize) * gridSize;
        for (float x = startX; x <= viewMax.x; x += gridSize)
        {
            ImVec2 p1 = GraphToScreen(ImVec2(x, viewMin.y));
            ImVec2 p2 = GraphToScreen(ImVec2(x, viewMax.y));
            drawList->AddLine(p1, p2, minorColor, lineThicknessMinor);
        }

        // Horizontal minor lines
        float startY = floorf(viewMin.y / gridSize) * gridSize;
        for (float y = startY; y <= viewMax.y; y += gridSize)
        {
            ImVec2 p1 = GraphToScreen(ImVec2(viewMin.x, y));
            ImVec2 p2 = GraphToScreen(ImVec2(viewMax.x, y));
            drawList->AddLine(p1, p2, minorColor, lineThicknessMinor);
        }

        // Draw major grid lines
        ImU32 majorColor = Theme::ToU32(colors.Grid_Major);
        float lineThicknessMajor = 1.5f / Zoom;

        // Vertical major lines
        float majorStartX = floorf(viewMin.x / majorGridSize) * majorGridSize;
        for (float x = majorStartX; x <= viewMax.x; x += majorGridSize)
        {
            ImVec2 p1 = GraphToScreen(ImVec2(x, viewMin.y));
            ImVec2 p2 = GraphToScreen(ImVec2(x, viewMax.y));
            drawList->AddLine(p1, p2, majorColor, lineThicknessMajor);
        }

        // Horizontal major lines
        float majorStartY = floorf(viewMin.y / majorGridSize) * majorGridSize;
        for (float y = majorStartY; y <= viewMax.y; y += majorGridSize)
        {
            ImVec2 p1 = GraphToScreen(ImVec2(viewMin.x, y));
            ImVec2 p2 = GraphToScreen(ImVec2(viewMax.x, y));
            drawList->AddLine(p1, p2, majorColor, lineThicknessMajor);
        }

        // Draw origin axes (0,0 lines)
        ImU32 axisColor = Theme::ToU32(colors.Accent_Primary, 0.3f);
        float axisThickness = 2.0f / Zoom;

        // Check if origin is in view
        ImVec2 originScreen = GraphToScreen(ImVec2(0, 0));
        if (originScreen.x >= AbsoluteRect.Min.x && originScreen.x <= AbsoluteRect.Max.x)
        {
            ImVec2 p1 = GraphToScreen(ImVec2(0, viewMin.y));
            ImVec2 p2 = GraphToScreen(ImVec2(0, viewMax.y));
            drawList->AddLine(p1, p2, axisColor, axisThickness);
        }
        if (originScreen.y >= AbsoluteRect.Min.y && originScreen.y <= AbsoluteRect.Max.y)
        {
            ImVec2 p1 = GraphToScreen(ImVec2(viewMin.x, 0));
            ImVec2 p2 = GraphToScreen(ImVec2(viewMax.x, 0));
            drawList->AddLine(p1, p2, axisColor, axisThickness);
        }
    }
   
    //node dragging logic
    void GraphView::BeginDragNode(std::shared_ptr<GraphNode> n)
    {
        if (DraggedNode)
        {
            EndDragNode();
        }
        DraggedNode = std::move(n);
    }

    void GraphView::UpdateDragNode(const ImVec2& mouseDelta)
    {
        if (DraggedNode)
        {
            DraggedNode->GraphPos += mouseDelta / Zoom;
        }
    }

    void GraphView::EndDragNode()
    {
        DraggedNode = nullptr;
    }

    bool GraphView::OnMouseWheel(WidgetEvent& e)
    {
        ImVec2 OldMouseGraphPos = ScreenToGraph(e.MousePos);
        Zoom = std::clamp(Zoom + e.Value.x * 0.2f, ZoomRange.x, ZoomRange.y);
        //adjust to keep mouse if correct position in graph
        ScrollOffset += ScreenToGraph(e.MousePos) - OldMouseGraphPos;
        return true;
    }

    bool GraphView::OnMouseMove(WidgetEvent& e)
    {
        if (DraggedNode)
        {
            UpdateDragNode(e.Value);
            return true;
        }

        //panning
        if (ImGui::IsMouseDown(ImGuiMouseButton_Middle))
        {
            ScrollOffset += e.Value / Zoom; //zoom aware scrolling
            return true;
        }
        return false;
    }

    void GraphView::SetFocusedNode(std::weak_ptr<GraphNode> n)
    {
        FocusedNode = n;
        //TODO: check for actual change before broadcasting
        OnFocusedNodeChanged(std::move(n));
    }

    void GraphView::PushEvent(ARC::Event&& e)
    {
        mEventDispatcher.PushEvent(std::move(e));
    }

    bool GraphView::OnMouseClick(WidgetEvent& e)
    {
        return false;
    }

    bool GraphView::OnMouseRelease(WidgetEvent& e)
    {
        if (DraggedNode && e.Key == ImGuiMouseButton_Left)
        {
            EndDragNode();
            return true;
        }
        return false;
    }
}
