#pragma once
#include "GraphPin.h"
#include "UI_VerticalBox.h"
#include <vector>
#include <memory>
#include <nlohmann.hpp>
namespace NodeEditor
{
class GraphNode : public Widget, public std::enable_shared_from_this<GraphNode>
{
public:
    std::string Title;
    ImVec2 GraphPos = { 0, 0 }; // position in graph space (not screen)
    ImVec2 NodeSize = { 160, 80 };// original node size
    size_t NodeId = -1;
    uint64_t DocumentId = 0;
    std::string TypeKey;

    // Node state flags
    bool bIsExecuting = false;
    bool bHasError = false;
    bool bIsDisabled = false;

    virtual nlohmann::json SaveProperties() const;
    virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic);
    virtual nlohmann::json SavePins() const;
    virtual bool LoadPins(const nlohmann::json& value, std::string& diagnostic);

    std::vector<std::shared_ptr<GraphPin>> Inputs;
    std::vector<std::shared_ptr<GraphPin>> Outputs;


    GraphNode(const std::string& title);

    //custom layout based on graph layout
    void UpdateLayout(const Rect& ParentRect)override;

    virtual void DrawContextMenu();
    virtual void DrawContents() {}

    // widget overrides
    virtual void Draw() override;
    virtual bool OnMouseClick(WidgetEvent& e) override;
    virtual bool OnMouseRelease(WidgetEvent& e) override;
    virtual bool OnMouseMove(WidgetEvent& e) override;
    virtual bool OnMouseEnter(WidgetEvent& e) override;
    virtual bool OnMouseLeave(WidgetEvent& e) override;
    virtual bool OnFocusGained(WidgetEvent& Even)override;
    virtual bool OnFocusLost(WidgetEvent& Even)override;
    virtual void Tick(double DeltaTime) override;

    inline class GraphView* GetGraph()const;

    // convenience to add pins
    void AddPin(std::shared_ptr<GraphPin> pin);

    //utilities
    void DisconnectAll();
    void DeleteNode();
    void DublicateNode();

    // Animation helpers
    void StartCreationAnimation();
    void StartDeletionAnimation(std::function<void()> onComplete);

protected:
    std::shared_ptr<UI_VerticalBox> VB_InPins;
    std::shared_ptr<UI_VerticalBox> VB_OutPins;

    // Animation state
    float m_CreationAnim = 1.0f;  // 0.0 -> 1.0
    float m_DeletionAnim = 0.0f;  // 0.0 -> 1.0 (when deleting)
    float m_HoverAnim = 0.0f;     // 0.0 -> 1.0
    float m_SelectedAnim = 0.0f;  // 0.0 -> 1.0
    float m_ExecutingAnim = 0.0f; // pulsing animation
    std::function<void()> m_DeletionCallback;
    bool m_PendingDeletion = false;
};

}
