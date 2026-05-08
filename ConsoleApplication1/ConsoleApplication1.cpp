

#include <SFML/Graphics.hpp>
#include <optional>
#include <cstdlib>
#include <ctime>
#include <iostream>
int main()
{

    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "SmashZone");

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    sf::RectangleShape player(sf::Vector2f(60.f, 60.f));
    player.setFillColor(sf::Color::Cyan);
    player.setPosition({ 370.f, 500.f });

    sf::RectangleShape enemy(sf::Vector2f(50.f, 50.f));
    enemy.setFillColor(sf::Color::Red);
    enemy.setPosition({ 300.f, 0.f });

    float enemySpeed = 0.25f;
    int score = 0;
    bool gameOver = false;

   
    while (window.isOpen())
    {
        while (std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }
                
        
        if (!gameOver)
        {

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            {
                player.move({ -0.3f, 0.f });
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            {
                player.move({ 0.3f, 0.f });
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
            {
                player.move({ 0.f, -0.3f });
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
            {
                player.move({ 0.f, 0.3f });
            }

                enemy.move({ 0.f, enemySpeed });


                sf::Vector2f playerPosition = player.getPosition();

                if (playerPosition.x < 0)
                    player.setPosition({ 0.f, playerPosition.y });

                if (playerPosition.x > 740)
                    player.setPosition({ 740.f, playerPosition.y });

                if (playerPosition.y < 0)
                    player.setPosition({ playerPosition.x, 0.f });

                if (playerPosition.y > 540)
                    player.setPosition({ playerPosition.x, 540.f });

                

                if (enemy.getPosition().y > 600)
                {
                    float randomX = static_cast<float>(std::rand() % 750);
                    enemy.setPosition({ randomX, 0.f });
                    score++;
                    enemySpeed += 0.05f;
                }

                if (player.getGlobalBounds().findIntersection(enemy.getGlobalBounds()))
                {
                    gameOver = true;
                    player.setFillColor(sf::Color::Yellow);
                }
            }
        if (gameOver && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
        {
            gameOver = false;
            score = 0;
            enemySpeed = 0.25;

            player.setFillColor(sf::Color::Cyan);
            player.setPosition({ 370.f, 500.f });

            enemy.setPosition({ 300.f, 0.f });

           
        }

            window.clear();
            window.draw(player);
            window.draw(enemy);
            window.display();
        }
    return 0;
    }

        
   