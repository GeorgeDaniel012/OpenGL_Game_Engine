#pragma once

#include <imgui/imgui.h>
#include <imgui/imgui_stdlib.h>
#include "ui_element.h"
#include "../scene/scene.h"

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
	Scene* activeScene = Scene::activeScene;

	for (auto& child : node.children()) {
		const char* childName = child.name();
		const char* sameLine = child.attribute("sameLine").value();
		bool onSameLine;
		if (strcmp(sameLine, "1") == 0 || strcmp(sameLine, "true") == 0) {
			onSameLine = true;
		}
		else {
			onSameLine = false;
		}

		if (strcmp(childName, "CollapsingHeader") == 0) {
			const char* name = child.attribute("name").value();

			CollapsingHeader* collapsingHeader = new CollapsingHeader(std::string(name));
			collapsingHeader->AddDescendants(child);

			AddChild(collapsingHeader);
		}
		else if (strcmp(childName, "Text") == 0) {
			const char* xmlText = child.text().get();

			Text* text = new Text(xmlText, onSameLine);

			AddChild(text);
		}
		else if (strcmp(childName, "SeparatorText") == 0) {
			const char* text = child.attribute("text").value();

			SeparatorText* separatorText = new SeparatorText(text);

			AddChild(separatorText);
		}
		else if (strcmp(childName, "Input") == 0) {
			const char* text = child.attribute("text").value();
			const char* type = child.attribute("type").value();
			const char* value = child.attribute("value").value();
			const char* defaultValue = child.attribute("defaultValue").value();

			InputType inputType = INPUT_STRING;
			if (strcmp(type, "string") == 0) {
				inputType = INPUT_STRING;
				activeScene->SetString(value, defaultValue);
			}
			else if (strcmp(type, "int") == 0) {
				inputType = INPUT_INT;
				activeScene->SetInt(value, strtol(defaultValue, nullptr, 10));
			}
			else if (strcmp(type, "float") == 0) {
				inputType = INPUT_FLOAT;
				activeScene->SetFloat(value, strtof(defaultValue, nullptr));
			}
			Input* input = new Input(text, inputType, value, onSameLine);

			AddChild(input);
		}
		else if (strcmp(childName, "Checkbox") == 0) {
			const char* text = child.attribute("text").value();
			const char* value = child.attribute("value").value();
			const char* defaultValue = child.attribute("defaultValue").value();

			if (strcmp(defaultValue, "1") == 0 || strcmp(defaultValue, "true") == 0) {
				activeScene->SetBool(value, true);
			}
			else {
				activeScene->SetBool(value, false);
			}

			Checkbox* checkbox = new Checkbox(text, value, onSameLine);

			AddChild(checkbox);
		}
		else if (strcmp(childName, "Radio") == 0) {
			const char* text = child.attribute("text").value();
			const char* type = child.attribute("text").value();
			const char* value = child.attribute("value").value();
			const char* defaultValue = child.attribute("defaultValue").value();
			const char* setTo = child.attribute("setTo").value();
			const char* isDefault = child.attribute("isDefault").value();

			if (strcmp(isDefault, "1") == 0 || strcmp(isDefault, "true") == 0) {
				activeScene->SetInt(value, strtol(defaultValue, nullptr, 10));
			}

			Radio* radio = new Radio(text, value, strtol(setTo, nullptr, 10), onSameLine);

			AddChild(radio);
		}
		else if (strcmp(childName, "Button") == 0) {
			const char* text = child.attribute("text").value();
			const char* onClick = child.attribute("onClick").value();

			Button* button = new Button(text);

			AddChild(button);
		}
	}
}

void GUIWindow::SetPosition(float xPos, float yPos)
{
	this->xPos = xPos;
	this->yPos = yPos;
}

void GUIWindow::SetSize(float width, float height)
{
	this->width = width;
	this->height = height;
}

void GUIWindow::Render()
{
	ImGui::SetNextWindowSize(ImVec2(width, height));
	ImGui::SetNextWindowPos(ImVec2(xPos, yPos));
	ImGui::Begin(name.c_str(), 0,
		ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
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

	if (sameLine) ImGui::SameLine();
}

void SeparatorText::Render()
{
	ImGui::SeparatorText(text.c_str());
}

void Input::Render()
{
	Scene* activeScene = Scene::activeScene;

	switch (type) {
	case INPUT_STRING:
		ImGui::InputText(text.c_str(), &activeScene->variablesString[value]);
		break;
	case INPUT_INT:
		ImGui::InputInt(text.c_str(), &activeScene->variablesInt[value]);
		break;
	case INPUT_FLOAT:
		ImGui::InputFloat(text.c_str(), &activeScene->variablesFloat[value]);
		break;
	}

	if (sameLine) ImGui::SameLine();
}

void Checkbox::Render()
{
	Scene* activeScene = Scene::activeScene;
	ImGui::Checkbox(text.c_str(), &activeScene->variablesBool[value]);

	if (sameLine) ImGui::SameLine();
}

void Radio::Render()
{
	Scene* activeScene = Scene::activeScene;
	ImGui::RadioButton(text.c_str(), &activeScene->variablesInt[value], setTo);
	
	if (sameLine) ImGui::SameLine();
}

void Button::Render()
{
	if (ImGui::Button(text.c_str())) {
		if (callbackFunc) callbackFunc();
	}
}
