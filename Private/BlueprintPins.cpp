#include "BlueprintPins.h"
#include "BlueprintNodes.h"
#include "NodeEditorRegistery.h"
#include <imgui/imgui_stdlib.h>

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Default_Factory::Create(NodeEditorRegistery* Registery) const
{
	return std::make_shared<NodeEditor::GraphPin>();
}

//flow pin
BlueprintFlowPin::BlueprintFlowPin()
{
	Role = NodeEditor::EPinRole::Flow;
	PinColor = IM_COL32(155, 155, 155, 255);
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Flow_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintFlowPin>();
}

//integer
BlueprintPin_Integer::BlueprintPin_Integer()
{
	PinColor = IM_COL32(0, 170, 255, 255);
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

//float
BlueprintPin_Float::BlueprintPin_Float()
{
	//specific color for each type
	PinColor = IM_COL32(40, 200, 120, 255);
	bDrawContent = true;
}

void BlueprintPin_Float::DrawPinContent()
{
	ImGui::PushItemWidth(60.f);
	ImGui::SameLine();
	ImGui::DragFloat("##val", &Value, 0.1, FLT_MIN, FLT_MAX, "%.3f", ImGuiSliderFlags_AlwaysClamp);
}

nlohmann::json BlueprintPin_Float::SaveProperties() const
{
	nlohmann::json Ar = nlohmann::json::object();
	Ar["value"] = Value;
	return Ar;
}

bool BlueprintPin_Float::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("value"))
	{
		Value = value["value"].get<float>();
		return true;
	}
	diagnostic = "missing 'value' property for float pin";
	return false;
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Float_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintPin_Float>();
}


//boolean
BlueprintPin_Boolean::BlueprintPin_Boolean()
{
	//specific color for each type
	PinColor = IM_COL32(220, 60, 60, 255);
	bDrawContent = true;
}

void BlueprintPin_Boolean::DrawPinContent()
{
	ImGui::PushItemWidth(60.f);
	ImGui::SameLine();
	ImGui::Checkbox("##val", &Value);
}

nlohmann::json BlueprintPin_Boolean::SaveProperties() const
{
	nlohmann::json Ar = nlohmann::json::object();
	Ar["value"] = Value;
	return Ar;
}

bool BlueprintPin_Boolean::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("value"))
	{
		Value = value["value"].get<bool>();
		return true;
	}
	diagnostic = "missing 'value' property for boolean pin";
	return false;
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Boolean_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintPin_Boolean>();
}



//string
BlueprintPin_String::BlueprintPin_String()
{
	//specific color for each type
	PinColor = IM_COL32(220, 80, 200, 255);
	bDrawContent = true;
}

void BlueprintPin_String::DrawPinContent()
{
	ImGui::PushItemWidth(60.f);
	ImGui::SameLine();
	ImGui::InputText("##val", &Value);
}

nlohmann::json BlueprintPin_String::SaveProperties() const
{
	nlohmann::json Ar = nlohmann::json::object();
	Ar["value"] = Value;
	return Ar;
}

bool BlueprintPin_String::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("value"))
	{
		Value = value["value"].get<std::string>();
		return true;
	}
	diagnostic = "missing 'value' property for string pin";
	return false;
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_String_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintPin_String>();
}