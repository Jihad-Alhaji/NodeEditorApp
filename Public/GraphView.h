#pragma once
#include"Widget.h"
#include<Graphics/SimpleTexture.h>
#include <vector>
#include <memory>
#include <string>
#include <utility>
#include"GraphNode.h"
#include <ArcCore/nlohmann.hpp>
#include <ResourceManagement/ISerializationInterface.h>
#include<Structures/Delegate.h>
#include<Event.h>
namespace NodeEditor
{

    class GraphView : public Widget, public ResourceManagement::Serialization::ISerializationInterface
    {
    public:
        using DocumentArchive = ResourceManagement::Serialization::ISerializationInterface::Serialzer_t;

        GraphView();

        virtual void Draw() override;
        virtual void Tick(double dt)override;

        // coordinate conversion
        ImVec2 ScreenToGraph(const ImVec2& screenPos) const;
        ImVec2 GraphToScreen(const ImVec2& graphPos) const;

        // nodes & connections management
        void AddNode(std::shared_ptr<GraphNode> node);
        std::vector<std::shared_ptr<GraphNode>> GetNodes() const;
        std::vector<std::shared_ptr<GraphConnection>> GetConnections() const;
        uint64_t GetNextDocumentNodeId() const { return NextDocumentNodeId; }
        const std::string& GetGraphTypeKey() const { return DocumentGraphType; }
        void SetGraphTypeKey(std::string typeKey) { DocumentGraphType = std::move(typeKey); }
        void ReplaceContents(std::vector<std::shared_ptr<GraphNode>> nodes, std::vector<std::shared_ptr<GraphConnection>> connections, uint64_t nextId);

        DocumentArchive SaveDocument(const std::string& graphType) const;
        bool LoadDocument(const DocumentArchive& document, const std::string& expectedGraphType, std::string& diagnostic);
        bool Load(const DocumentArchive& archive) override;
        void Save(DocumentArchive& archive) override;
        const std::string& GetPersistenceDiagnostic() const { return PersistenceDiagnostic; }

        void RemoveNode(size_t id);

        void AddConnection(std::shared_ptr<GraphConnection>&& conn);
        void RemoveConnection(size_t connId);

        //node dragging logic
        void BeginDragNode(std::shared_ptr<GraphNode> n);
        void UpdateDragNode(const ImVec2& mouseDelta);
        void EndDragNode();

        bool OnMouseWheel(WidgetEvent& e)override;
        bool OnMouseClick(WidgetEvent& e)override;
        bool OnMouseRelease(WidgetEvent& e)override;
        bool OnMouseMove(WidgetEvent& e)override;

        inline float GetZoom()const { return Zoom; }
        ImVec2 GetCanvasOrigin() const;
                // Public accessors for MiniMap
                const ImVec2& GetScrollOffset() const { return ScrollOffset; }
                ImVec2& GetScrollOffset() { return ScrollOffset; }
                const Rect& GetAbsoluteRect() const { return AbsoluteRect; }

                void SetFocusedNode(std::weak_ptr<GraphNode> n);
                Structures::TMultiDelegate<std::weak_ptr<GraphNode>> OnFocusedNodeChanged;

                void PushEvent(ARC::Event&& e);
            protected:
        // original fields
        std::shared_ptr<Graphics::SimpleTexture> Tex_BG;
        ImVec2 ScrollOffset;
        ImVec2 ZoomRange;
        float Zoom;
        float BGTextureTileing;

        size_t NodeIdCounter = 0;
        uint64_t NextDocumentNodeId = 1;
        std::string DocumentGraphType;
        std::string PersistenceDiagnostic;

        // nodes and connections
        std::unordered_map<size_t, std::shared_ptr<GraphNode>> Nodes;
        
        std::unordered_map<size_t,std::shared_ptr<GraphConnection>> Connections;
     
        std::shared_ptr<GraphNode> DraggedNode;

        std::weak_ptr<GraphNode> FocusedNode;

        ARC::EventDispatcher mEventDispatcher;

        // drawing helpers
        void DrawBackgroundGrid();
        void DrawConnections();
        void DrawNodes();


        virtual void DrawConnection(const GraphConnection& con);
        virtual void DrawContextMenu();
    };
}
