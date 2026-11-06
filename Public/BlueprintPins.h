#pragma once
#include "GraphPin.h"
#include "NodeGraphFactories.h"
#include <memory>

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
