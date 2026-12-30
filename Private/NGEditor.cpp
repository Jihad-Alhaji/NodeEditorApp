#include "NGEditor.h"
#include"GraphView.h"
#include"UI_HorizontalBox.h"
#include"UI_VerticalBox.h"
#include"MiniMap.h"

namespace NodeEditor
{
	NGEditor::NGEditor(std::shared_ptr<GraphView> EditedGraph):Widget("")
	{
		Graph = EditedGraph;
		Name = Graph->GetName() + " Editor";
		HB_Main = std::make_shared<UI_HorizontalBox>();

		HB_Main->AddChild(Graph);

		VB_Details = std::make_shared<UI_VerticalBox>();
		HB_Main->AddChild(VB_Details);

		// Create MiniMap widget
		MiniMapWidget = std::make_shared<MiniMap>(Graph);
		MiniMapWidget->SetSize(ImVec2(200, 150));
		MiniMapWidget->SetVisible(true);

		AddChild(HB_Main);
		AddChild(MiniMapWidget); // Add as overlay child

		bTickAllowed = true;
	}
	void NGEditor::Draw()
	{
		bool bOpen = bVisible;

		ImGui::SetNextWindowSize(Size, ImGuiCond_FirstUseEver);
		if (!ImGui::Begin(Name.c_str(), &bOpen))
		{
			SetVisible(false);
			return;
		}
		else if (!bOpen) // close was pressed
		{
			SetVisible(false);
			ImGui::End();
			return;
		}

		//this so we update children based on our own rect , ignoting parent restrictiosn
		Size =  ImGui::GetContentRegionAvail();
		AbsoluteRect.Min = ImGui::GetWindowContentRegionMin() + ImGui::GetWindowPos();
		AbsoluteRect.Max = ImGui::GetWindowContentRegionMax() + ImGui::GetWindowPos();

		Widget::Draw();
		ImGui::End();
	}

	void NGEditor::UpdateLayout(const Rect& ParentRect)
	{
		HB_Main->SetSize(Size);
		Graph->SetSize(Size * ImVec2{ UI_MainPanelSplit,1 });
		VB_Details->SetSize(Size - Graph->GetSize());

		// Position MiniMap in bottom-right corner of GraphView
		if (MiniMapWidget)
		{
			ImVec2 graphSize = Graph->GetSize();
			ImVec2 miniMapSize = MiniMapWidget->GetSize();
			ImVec2 graphPos = Graph->GetAbsoluteRect().Min;

			// Position with padding from bottom-right
			float padding = 10.0f;
			MiniMapWidget->SetPosition(ImVec2(
				graphPos.x + graphSize.x - miniMapSize.x - padding,
				graphPos.y + graphSize.y - miniMapSize.y - padding
			));
		}

		for (auto& c : Children) {
			c->UpdateLayout(AbsoluteRect);
		}
	}
}

