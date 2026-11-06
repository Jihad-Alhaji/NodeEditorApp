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




