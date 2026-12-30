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
	PinDataType = "flow";
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Flow_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintFlowPin>();
}

//integer
BlueprintPin_Integer::BlueprintPin_Integer()
{
	PinDataType = "int";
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
	PinDataType = "float";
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
	PinDataType = "bool";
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
	PinDataType = "string";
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


// Vector2
BlueprintPin_Vector2::BlueprintPin_Vector2()
{
	PinDataType = "vector";
	bDrawContent = true;
}

void BlueprintPin_Vector2::DrawPinContent()
{
	ImGui::PushItemWidth(60.f);
	ImGui::SameLine();
	ImGui::DragFloat2("##val", &Value.x, 0.1f, FLT_MIN, FLT_MAX, "%.3f");
}

nlohmann::json BlueprintPin_Vector2::SaveProperties() const
{
	nlohmann::json Ar = nlohmann::json::object();
	Ar["x"] = Value.x;
	Ar["y"] = Value.y;
	return Ar;
}

bool BlueprintPin_Vector2::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("x") && value.contains("y"))
	{
		Value.x = value["x"].get<float>();
		Value.y = value["y"].get<float>();
		return true;
	}
	diagnostic = "missing 'x' or 'y' property for vector2 pin";
	return false;
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Vector2_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintPin_Vector2>();
}


// Vector3
BlueprintPin_Vector3::BlueprintPin_Vector3()
{
	PinDataType = "vector";
	bDrawContent = true;
}

void BlueprintPin_Vector3::DrawPinContent()
{
	ImGui::PushItemWidth(60.f);
	ImGui::SameLine();
	ImGui::DragFloat3("##val", &Value.x, 0.1f, FLT_MIN, FLT_MAX, "%.3f");
}

nlohmann::json BlueprintPin_Vector3::SaveProperties() const
{
	nlohmann::json Ar = nlohmann::json::object();
	Ar["x"] = Value.x;
	Ar["y"] = Value.y;
	Ar["z"] = Value.z;
	return Ar;
}

bool BlueprintPin_Vector3::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("x") && value.contains("y") && value.contains("z"))
	{
		Value.x = value["x"].get<float>();
		Value.y = value["y"].get<float>();
		Value.z = value["z"].get<float>();
		return true;
	}
	diagnostic = "missing 'x', 'y', or 'z' property for vector3 pin";
	return false;
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Vector3_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintPin_Vector3>();
}


// Vector4
BlueprintPin_Vector4::BlueprintPin_Vector4()
{
	PinDataType = "vector";
	bDrawContent = true;
}

void BlueprintPin_Vector4::DrawPinContent()
{
	ImGui::PushItemWidth(60.f);
	ImGui::SameLine();
	ImGui::DragFloat4("##val", &Value.x, 0.1f, FLT_MIN, FLT_MAX, "%.3f");
}

nlohmann::json BlueprintPin_Vector4::SaveProperties() const
{
	nlohmann::json Ar = nlohmann::json::object();
	Ar["x"] = Value.x;
	Ar["y"] = Value.y;
	Ar["z"] = Value.z;
	Ar["w"] = Value.w;
	return Ar;
}

bool BlueprintPin_Vector4::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("x") && value.contains("y") && value.contains("z") && value.contains("w"))
	{
		Value.x = value["x"].get<float>();
		Value.y = value["y"].get<float>();
		Value.z = value["z"].get<float>();
		Value.w = value["w"].get<float>();
		return true;
	}
	diagnostic = "missing 'x', 'y', 'z', or 'w' property for vector4 pin";
	return false;
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Vector4_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintPin_Vector4>();
}


// Rotator
BlueprintPin_Rotator::BlueprintPin_Rotator()
{
	PinDataType = "vector"; // Rotator is a 3D vector
	bDrawContent = true;
}

void BlueprintPin_Rotator::DrawPinContent()
{
	ImGui::PushItemWidth(60.f);
	ImGui::SameLine();
	ImGui::DragFloat3("##val", &Value.x, 1.0f, -360.0f, 360.0f, "%.1f");
}

nlohmann::json BlueprintPin_Rotator::SaveProperties() const
{
	nlohmann::json Ar = nlohmann::json::object();
	Ar["pitch"] = Value.x;
	Ar["yaw"] = Value.y;
	Ar["roll"] = Value.z;
	return Ar;
}

bool BlueprintPin_Rotator::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("pitch") && value.contains("yaw") && value.contains("roll"))
	{
		Value.x = value["pitch"].get<float>();
		Value.y = value["yaw"].get<float>();
		Value.z = value["roll"].get<float>();
		return true;
	}
	diagnostic = "missing 'pitch', 'yaw', or 'roll' property for rotator pin";
	return false;
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Rotator_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintPin_Rotator>();
}


// Transform
BlueprintPin_Transform::BlueprintPin_Transform()
{
	PinDataType = "object"; // Transform is a complex object
	bDrawContent = true;
}

void BlueprintPin_Transform::DrawPinContent()
{
	ImGui::PushItemWidth(60.f);
	ImGui::SameLine();
	if (ImGui::DragFloat3("Loc", &Location.x, 0.1f, FLT_MIN, FLT_MAX, "%.3f"))
	{
		// Location changed
	}
	ImGui::SameLine();
	if (ImGui::DragFloat3("Rot", &Rotation.x, 1.0f, -360.0f, 360.0f, "%.1f"))
	{
		// Rotation changed
	}
	ImGui::SameLine();
	if (ImGui::DragFloat3("Scl", &Scale.x, 0.1f, 0.001f, FLT_MAX, "%.3f"))
	{
		// Scale changed
	}
}

nlohmann::json BlueprintPin_Transform::SaveProperties() const
{
	nlohmann::json Ar = nlohmann::json::object();
	Ar["location"] = {{"x", Location.x}, {"y", Location.y}, {"z", Location.z}};
	Ar["rotation"] = {{"pitch", Rotation.x}, {"yaw", Rotation.y}, {"roll", Rotation.z}};
	Ar["scale"] = {{"x", Scale.x}, {"y", Scale.y}, {"z", Scale.z}};
	return Ar;
}

bool BlueprintPin_Transform::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("location") && value.contains("rotation") && value.contains("scale"))
	{
		auto& loc = value["location"];
		auto& rot = value["rotation"];
		auto& scl = value["scale"];

		if (loc.contains("x") && loc.contains("y") && loc.contains("z") &&
			rot.contains("pitch") && rot.contains("yaw") && rot.contains("roll") &&
			scl.contains("x") && scl.contains("y") && scl.contains("z"))
		{
			Location.x = loc["x"].get<float>();
			Location.y = loc["y"].get<float>();
			Location.z = loc["z"].get<float>();
			Rotation.x = rot["pitch"].get<float>();
			Rotation.y = rot["yaw"].get<float>();
			Rotation.z = rot["roll"].get<float>();
			Scale.x = scl["x"].get<float>();
			Scale.y = scl["y"].get<float>();
			Scale.z = scl["z"].get<float>();
			return true;
		}
	}
	diagnostic = "missing required properties for transform pin";
	return false;
}

std::shared_ptr<NodeEditor::GraphPin> BlueprintPin_Transform_Factory::Create(NodeEditorRegistery*) const
{
	return std::make_shared<BlueprintPin_Transform>();
}