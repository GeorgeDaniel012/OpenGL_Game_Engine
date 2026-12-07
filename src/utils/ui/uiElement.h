#pragma once

#include <vector>
#include <string>
#include <pugixml/pugixml.hpp>

enum InputType {
	INPUT_STRING,
	INPUT_INT,
	INPUT_FLOAT,
	INPUT_BOOL
};

class UIElement {
public:
	virtual void Render() = 0;
};

class InlineUIElement : public UIElement {
public:
	InlineUIElement(bool sameLine = false) : sameLine(sameLine)
	{
	}
protected:
	bool sameLine;
};

class BlockUIElement : public UIElement {
public:
	void AddChild(UIElement* element);
	void RemoveChild(UIElement* element);
	void AddDescendants(pugi::xml_node node);
protected:
	std::vector<UIElement*> children;
};

class GUIWindow : public BlockUIElement {
public:
	GUIWindow(std::string name, float xPos, float yPos, float width, float height) :
		name(name), xPos(xPos), yPos(yPos), width(width), height(height)
	{
	}

	void SetPosition(float xPos, float yPos);
	void SetSize(float width, float height);

	void Render() override;
private:
	std::string name;
	float xPos, yPos, width, height;
};

class CollapsingHeader : public BlockUIElement {
public:
	CollapsingHeader(std::string name) : name(name)
	{
	}

	void Render() override;
private:
	std::string name;
};

class Text : public InlineUIElement {
public:
	Text(std::string text, bool sameLine = false) : text(text), InlineUIElement(sameLine)
	{
	}

	void Render() override;
private:
	std::string text;
};

class SeparatorText : public InlineUIElement {
public:
	SeparatorText(std::string text) : text(text)
	{
	}

	void Render() override;
private:
	std::string text;
};

class Input : public InlineUIElement {
public:
	Input(std::string text, InputType type, std::string value, bool sameLine = false) :
		text(text), type(type), value(value), InlineUIElement(sameLine)
	{
	}

	void Render() override;
protected:
	std::string text, value;
	InputType type;
};

class Checkbox : public Input {
public:
	Checkbox(std::string text, std::string value, bool sameLine = false) :
		Input(text, (InputType)INPUT_BOOL, value, sameLine)
	{
	}

	void Render() override;
};

class Radio : public InlineUIElement {
public:
	Radio(std::string text, std::string value, int setTo, bool sameLine = false) :
		text(text), value(value), setTo(setTo), InlineUIElement(sameLine)
	{
	}

	void Render() override;
private:
	std::string text, value;
	int setTo;
};

class Button : public InlineUIElement {
public:
	// can be nullptr for now, will have to see how to create callbacks
	// and attach them to buttons later on
	Button(std::string text, void (*callbackFunc)() = nullptr) : text(text), callbackFunc(callbackFunc)
	{
	}

	void Render() override;
private:
	std::string text;
	void (*callbackFunc)();
};