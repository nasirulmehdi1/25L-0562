#include "UI.h"
Button::Button() {}
void Button::create(float x, float y, float w, float h, const char* label, sf::Font& font, sf::Color bgColor)
{
    rect.setPosition(x, y);
    rect.setSize(sf::Vector2f(w, h));
    rect.setFillColor(bgColor);
    rect.setOutlineColor(sf::Color::White);
    rect.setOutlineThickness(2);

    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(18);
    text.setFillColor(sf::Color::White);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x + w / 2.0f, y + h / 2.0f);
}

bool Button::isClicked(int mx, int my)
{
    return rect.getGlobalBounds().contains((float)mx, (float)my);
}

void Button::draw(sf::RenderWindow& window)
{
    window.draw(rect);
    window.draw(text);
}

TextBox::TextBox() : len(0), isActive(false), isPassword(false), capacity(100)
{
    buffer = new char[capacity];
    for (int i = 0; i < capacity; i++)
    {
        buffer[i] = '\0';
    }
}

TextBox::~TextBox()
{
    if (buffer) 
    {
        delete[] buffer;
    }
}

void TextBox::create(float x, float y, float w, float h, sf::Font& font, bool pass)
{
    rect.setPosition(x, y);
    rect.setSize(sf::Vector2f(w, h));
    rect.setFillColor(sf::Color(40, 40, 45));
    rect.setOutlineThickness(2);
    rect.setOutlineColor(sf::Color(100, 100, 100));

    textDisplay.setFont(font);
    textDisplay.setCharacterSize(18);
    textDisplay.setFillColor(sf::Color::White);
    textDisplay.setPosition(x + 5, y + 5);

    isPassword = pass;
}

bool TextBox::checkFocus(int mx, int my)
{
    isActive = rect.getGlobalBounds().contains((float)mx, (float)my);
    if (isActive)
    {
        rect.setOutlineColor(sf::Color(0, 150, 255));
    }
    else 
    {
        rect.setOutlineColor(sf::Color(100, 100, 100));
    }
    return isActive;
}

void TextBox::handleInput(sf::Uint32 unicode)
{
    if (!isActive)
    {
        return;
    }
    if (unicode == '\b' && len > 0)
    {
        buffer[--len] = '\0';
    }
    else if (unicode >= 32 && unicode <= 126 && len < (capacity - 1))
    {
        buffer[len++] = static_cast<char>(unicode);
        buffer[len] = '\0';
    }
}

const char* TextBox::getText() const
{
    return buffer;
}

void TextBox::clear()
{
    len = 0;
    buffer[0] = '\0';  
}

void TextBox::draw(sf::RenderWindow& window)
{
    window.draw(rect);
    if (isPassword)
    {
        char* stars = new char[len + 1];
        for (int i = 0; i < len; i++) {
            stars[i] = '*';
        }
        stars[len] = '\0';
        textDisplay.setString(stars);
        delete[] stars;
    }
    else
    {
        textDisplay.setString(buffer);
    }
    window.draw(textDisplay);
}