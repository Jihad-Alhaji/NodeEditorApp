#pragma once
#include "BlueprintNode.h"
#include "GraphPin.h"
#include <string>


class BlueprintStartNode : public BlueprintNode 
{ 
	public: BlueprintStartNode(); 
	bool Execute() override { return true; } 
	bool IsStartNode() const override { return true; } 
};

class BlueprintPrintMessageNode : public BlueprintNode
{
	public: BlueprintPrintMessageNode();
		  nlohmann::json SaveProperties() const override;
		  bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	std::string Message = "Hello from my workflow"; 
	bool Execute() override;
	protected: void DrawContents() override;
};

struct BlueprintStartNode_Factory : public GraphNodeFactory 
{ 
	std::string GetTypeKey() const override { return "Start"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(class NodeEditorRegistery*) const override; 
};

struct BlueprintPrintMessageNode_Factory : public GraphNodeFactory 
{ 
	std::string GetTypeKey() const override { return "Print Message"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(class NodeEditorRegistery*) const override; 
};


