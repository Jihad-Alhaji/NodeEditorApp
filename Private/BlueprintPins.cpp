#include "BlueprintPins.h"
#include "BlueprintNodes.h"
#include "NodeEditorRegistery.h"
#include <ArcLog/LogSystem.h>

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Default_Factory::Create(NodeEditorRegistery* Registery) const
{
	return std::make_shared<NodeEditor::GraphPin>();
}


BlueprintFlowPin::BlueprintFlowPin()
{
	Role = NodeEditor::EPinRole::Flow;
	PinColor = IM_COL32(155, 155, 155, 255);
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Flow_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintFlowPin>();
}

BlueprintPin_Integer::BlueprintPin_Integer()
{
	PinColor = IM_COL32(20, 220, 210, 220);
	bDrawContent = true;
}

void BlueprintPin_Integer::DrawPinContent()
{
	ImGui::PushItemWidth(60.f);
	ImGui::SameLine();
	ImGui::DragInt("##val", &Value, 1.f, INT_MIN, INT_MAX, "%d", ImGuiSliderFlags_AlwaysClamp);
}

nlohmann::json BlueprintPin_Integer::SaveProperties() const
{
	nlohmann::json Ar = nlohmann::json::object();
	Ar["value"] = Value;
	return Ar;
}

bool BlueprintPin_Integer::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("value"))
	{
		Value = value["value"].get<int>();
		return true;
	}
	diagnostic = "missing 'value' property for integer pin";
	return false;
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Integer_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintPin_Integer>();
}
