#include <vector>
#include <SFML/Graphics.hpp>

struct Entity
{
    float x;
    float y;
};

int main()
{
    auto window = sf::RenderWindow(sf::VideoMode({1920u, 1080u}), "Ronin", sf::Style::None, sf::State::Fullscreen);
    window.setFramerateLimit(144);

    std::vector<Entity> mgr{};

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    window.close();
                else if (keyPressed->scancode ==sf::Keyboard::Scancode::Space)
                {
                    mgr.push_back(Entity{ 30.0f, 30.0f * mgr.size()});
                }
            }
        }

        window.clear();

        for (auto& entity : mgr)
        {
            auto shape = sf::CircleShape {10.0};
            shape.setPosition(sf::Vector2f { entity.x, entity.y } );
            window.draw(shape);
        }

        window.display();
    }
}
