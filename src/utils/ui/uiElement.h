#include <vector>
#include <string>
#include <pugixml/pugixml.hpp>

class UIElement {
public:
	virtual void Render() = 0;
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
	GUIWindow(std::string name) : name(name)
	{
	}

	void Render() override;
private:
	std::string name;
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

class InlineUIElement : public UIElement {

};

class Text : public InlineUIElement {
public:
	Text(std::string text) : text(text)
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