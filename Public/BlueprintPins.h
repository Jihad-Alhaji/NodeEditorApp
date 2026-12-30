#pragma once
#include "GraphPin.h"
#include "NodeGraphFactories.h"
#include <memory>
#include <glm/glm.hpp>

//placeholder pin does nothing
class BlueprintPin_Default_Factory : public GraphPinFactory
{
	public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};

//flow pin
class BlueprintFlowPin : public NodeEditor::GraphPin
{
	public: BlueprintFlowPin();
};

class BlueprintPin_Flow_Factory : public GraphPinFactory 
{ 
	public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override; 
};


//integer pin
class BlueprintPin_Integer : public NodeEditor::GraphPin
{
public: 
	BlueprintPin_Integer();
	void DrawPinContent() override;
	virtual nlohmann::json SaveProperties() const override;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;

	int Value = 0;
};

class BlueprintPin_Integer_Factory : public GraphPinFactory
{
	public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};

// float pin
class BlueprintPin_Float : public NodeEditor::GraphPin
{
public:
	BlueprintPin_Float();
	void DrawPinContent() override;
	virtual nlohmann::json SaveProperties() const override;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;

	float Value = 0.0f;
};

class BlueprintPin_Float_Factory : public GraphPinFactory
{
public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};


// boolean pin
class BlueprintPin_Boolean : public NodeEditor::GraphPin
{
public:
	BlueprintPin_Boolean();
	void DrawPinContent() override;
	virtual nlohmann::json SaveProperties() const override;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Value = false;
};

class BlueprintPin_Boolean_Factory : public GraphPinFactory
{
public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};


// string pin
class BlueprintPin_String : public NodeEditor::GraphPin
{
public:
	BlueprintPin_String();
	void DrawPinContent() override;
	virtual nlohmann::json SaveProperties() const override;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	std::string Value;
};

class BlueprintPin_String_Factory : public GraphPinFactory
{
public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};


// Vector2 pin
class BlueprintPin_Vector2 : public NodeEditor::GraphPin
{
public:
	BlueprintPin_Vector2();
	void DrawPinContent() override;
	virtual nlohmann::json SaveProperties() const override;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;

	glm::vec2 Value = {0.0f, 0.0f};
};

class BlueprintPin_Vector2_Factory : public GraphPinFactory
{
public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};


// Vector3 pin
class BlueprintPin_Vector3 : public NodeEditor::GraphPin
{
public:
	BlueprintPin_Vector3();
	void DrawPinContent() override;
	virtual nlohmann::json SaveProperties() const override;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;

	glm::vec3 Value = {0.0f, 0.0f, 0.0f};
};

class BlueprintPin_Vector3_Factory : public GraphPinFactory
{
public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};


// Vector4 pin
class BlueprintPin_Vector4 : public NodeEditor::GraphPin
{
public:
	BlueprintPin_Vector4();
	void DrawPinContent() override;
	virtual nlohmann::json SaveProperties() const override;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;

	glm::vec4 Value = {0.0f, 0.0f, 0.0f, 0.0f};
};

class BlueprintPin_Vector4_Factory : public GraphPinFactory
{
public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};


// Rotator pin (Pitch, Yaw, Roll)
class BlueprintPin_Rotator : public NodeEditor::GraphPin
{
public:
	BlueprintPin_Rotator();
	void DrawPinContent() override;
	virtual nlohmann::json SaveProperties() const override;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;

	glm::vec3 Value = {0.0f, 0.0f, 0.0f}; // Pitch, Yaw, Roll in degrees
};

class BlueprintPin_Rotator_Factory : public GraphPinFactory
{
public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};


// Transform pin (Location, Rotation, Scale)
class BlueprintPin_Transform : public NodeEditor::GraphPin
{
public:
	BlueprintPin_Transform();
	void DrawPinContent() override;
	virtual nlohmann::json SaveProperties() const override;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;

	glm::vec3 Location = {0.0f, 0.0f, 0.0f};
	glm::vec3 Rotation = {0.0f, 0.0f, 0.0f}; // Pitch, Yaw, Roll in degrees
	glm::vec3 Scale = {1.0f, 1.0f, 1.0f};
};

class BlueprintPin_Transform_Factory : public GraphPinFactory
{
public: std::shared_ptr<NodeEditor::GraphPin> Create(class NodeEditorRegistery*) const override;
};
