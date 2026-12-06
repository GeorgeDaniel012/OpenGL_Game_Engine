#include <imgui/imgui.h>
#include "uiElement.h"

void GUIWindow::Render()
{
	ImGui::Begin(name.c_str());
	for (auto &child : children) {
		child->Render();
	}
	ImGui::End();
}

void CollapsingHeader::Render()
{
	if (ImGui::CollapsingHeader(name.c_str())) {
		for (auto &child : children) {
			child->Render();
		}
	}
}

void Text::Render()
{
	ImGui::Text(text.c_str());
}

void SeparatorText::Render()
{
	ImGui::SeparatorText(text.c_str());
}

void BlockUIElement::AddChild(UIElement* element)
{
	children.push_back(element);
}

void BlockUIElement::RemoveChild(UIElement* element)
{
	children.erase(
		std::remove(children.begin(), children.end(), element), children.end()
	);
}

void BlockUIElement::AddDescendants(pugi::xml_node node)
{
	for (auto &child : node.children()) {
		const char* childName = child.name();

		if (strcmp(childName, "CollapsingHeader") == 0) {
			const char* name = child.attribute("name").value();

			CollapsingHeader* collapsingHeader = new CollapsingHeader(std::string(name));
			collapsingHeader->AddDescendants(child);

			AddChild(collapsingHeader);
		}
		else if (strcmp(childName, "Text") == 0) {
			const char* xmlText = child.text().get();

			Text* text = new Text(xmlText);

			AddChild(text);
		}
		else if (strcmp(childName, "SeparatorText") == 0) {
			const char* text = child.attribute("text").value();

			SeparatorText* separatorText = new SeparatorText(text);

			AddChild(separatorText);
		}
	}
}