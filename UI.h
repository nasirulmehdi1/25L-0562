#pragma once
#include <SFML/Graphics.hpp>
class Button 
{
private:
    sf::RectangleShape rect;
    sf::Text text;
public:
    Button();
    void create(float x, float y, float w, float h, const char* label, sf::Font& font, sf::Color bgColor);
    bool isClicked(int mx, int my);
    void draw(sf::RenderWindow& window);
};
class TextBox 
{
private:
    sf::RectangleShape rect;
    sf::Text textDisplay;
    char* buffer;
    int capacity;
    int len;
    bool isActive;
    bool isPassword;
public:
    TextBox();
    ~TextBox();
    void create(float x, float y, float w, float h, sf::Font& font, bool pass = false);
    void handleInput(sf::Uint32 unicode);
    bool checkFocus(int mx, int my);
    const char* getText() const;
    void clear();
    void draw(sf::RenderWindow& window);
};