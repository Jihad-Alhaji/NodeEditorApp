#pragma once
#include "GraphPin.h"
#include "NodeGraphFactories.h"
#include <memory>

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



