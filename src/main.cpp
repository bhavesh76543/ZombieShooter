#include <iostream>
#include <cstdlib>
#include <SFML/Graphics.hpp>

#include "System/GameWorld.hpp"
#include "System/GameRender.hpp"

#include "Bot.hpp"
#include "Props/Props.hpp"
#include "Turret.hpp"
#include "Hunter.hpp"
#include "Zombie.hpp"

#define WIN_WIDTH 1600
#define WIN_HEIGHT 900

#include "System/Utils.hpp"

enum class GameState
{
    MAIN_MENU,
    PLAYING,
    PAUSED,
    DEAD
};

int main()
{
    sf::ContextSettings settings;
    settings.antialiasingLevel = 0;

    sf::RenderWindow window(
        sf::VideoMode(WIN_WIDTH, WIN_HEIGHT),
        "Zombie Shooter",
        sf::Style::Default,
        settings
    );

    window.setFramerateLimit(60);

    // =========================
    // GAME STATE
    // =========================

    GameState currentState = GameState::MAIN_MENU;

    // =========================
    // FONT
    // =========================

    sf::Font font;

    if (!font.loadFromFile("data/Fonts/mrsmonster.ttf"))
    {
        std::cout << "Font failed to load!\n";
    }

    // =========================
    // MAIN MENU
    // =========================

    sf::Text title("Zombie Shooter", font, 80);
    title.setPosition(570, 120);
    title.setFillColor(sf::Color::Red);

    sf::RectangleShape startButton(sf::Vector2f(300, 80));
    startButton.setPosition(650, 300);
    startButton.setFillColor(sf::Color(60, 60, 60));

    sf::Text startText("START", font, 40);
    startText.setPosition(745, 315);

    sf::RectangleShape exitButton(sf::Vector2f(300, 80));
    exitButton.setPosition(650, 420);
    exitButton.setFillColor(sf::Color(60, 60, 60));

    sf::Text exitText("EXIT", font, 40);
    exitText.setPosition(770, 435);

    // =========================
    // RESTART BUTTON
    // =========================

    sf::RectangleShape restartButton(sf::Vector2f(300, 80));
    restartButton.setPosition(650, 300);
    restartButton.setFillColor(sf::Color(60, 60, 60));

    sf::Text restartText("RESTART", font, 40);
    restartText.setPosition(720, 315);

    // =========================
    // PAUSE / DEAD TEXT
    // =========================

    sf::Text pausedText("PAUSED", font, 70);
    pausedText.setPosition(680, 150);

    sf::Text deadText("YOU DIED", font, 70);
    deadText.setPosition(650, 150);

    // =========================
    // GAME INIT
    // =========================

    GameRender::initialize(WIN_WIDTH, WIN_HEIGHT);

    GameWorld world;
    world.initEventHandler(window);

    Hunter::registerObject(&world);

    bool gameInitialized = false;
    Hunter* player = nullptr;

    int waveCount = 0;

    // =========================
    // GAME LOOP
    // =========================

    while (window.isOpen())
    {
        // =========================
        // EVENTS
        // =========================

        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            // =========================
            // KEYBOARD
            // =========================

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Escape)
                {
                    if (currentState == GameState::PLAYING)
                    {
                        currentState = GameState::PAUSED;
                    }
                    else if (currentState == GameState::PAUSED)
                    {
                        currentState = GameState::PLAYING;
                    }
                }
            }

            // =========================
            // MOUSE
            // =========================

            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    sf::Vector2f mousePos =
                        window.mapPixelToCoords(
                            sf::Mouse::getPosition(window)
                        );

                    // =========================
                    // MAIN MENU
                    // =========================

                    if (currentState == GameState::MAIN_MENU)
                    {
                        if (startButton.getGlobalBounds().contains(mousePos))
                        {
                            currentState = GameState::PLAYING;
                        }

                        if (exitButton.getGlobalBounds().contains(mousePos))
                        {
                            window.close();
                        }
                    }

                    // =========================
                    // PAUSED
                    // =========================

                    else if (currentState == GameState::PAUSED)
                    {
                        if (restartButton.getGlobalBounds().contains(mousePos))
                        {
                            world.clear();

                            gameInitialized = false;
                            player = nullptr;

                            currentState = GameState::PLAYING;
                        }

                        if (exitButton.getGlobalBounds().contains(mousePos))
                        {
                            window.close();
                        }
                    }

                    // =========================
                    // DEAD
                    // =========================

                    else if (currentState == GameState::DEAD)
                    {
                        if (restartButton.getGlobalBounds().contains(mousePos))
                        {
                            world.clear();

                            gameInitialized = false;
                            player = nullptr;

                            currentState = GameState::PLAYING;
                        }

                        if (exitButton.getGlobalBounds().contains(mousePos))
                        {
                            window.close();
                        }
                    }
                }
            }
        }

        // =========================
        // GAME UPDATE
        // =========================

        if (currentState == GameState::PLAYING)
        {
            if (!gameInitialized)
            {
                world.initializeWeapons();

                world.getPhyManager().setGravity(Vec2(0, 0));

                player =
                    Hunter::newEntity(
                        static_cast<float>(MAP_SIZE / 2),
                        static_cast<float>(MAP_SIZE / 2)
                    );

                world.addEntity(player);



                Zombie* newZombie;

                for (int i(100); i--;)
                {
                    newZombie = Zombie::newEntity(
                        getRandUnder(static_cast<float>(MAP_SIZE)),
                        getRandUnder(static_cast<float>(MAP_SIZE))
                    );

                    newZombie->setTarget(player->getID());

                    world.addEntity(newZombie);
                }

                for (int i(0); i < 10; ++i)
                {
                    Light light;

                    light.position =
                        Vec2(
                            getRandUnder(2000.0f),
                            getRandUnder(2000.0f)
                        );

                    light.color =
                        sf::Color(
                            rand() % 255,
                            rand() % 255,
                            rand() % 255
                        );

                    light.radius =
                        getRandFloat(300.0f, 450.0f);

                    GameRender::getLightEngine().addDurableLight(light);
                }

                sf::Mouse::setPosition(
                    sf::Vector2i(WIN_WIDTH / 2 + 100, WIN_HEIGHT / 2)
                );

                gameInitialized = true;
            }

            // =========================
            // WAVE SPAWNING
            // =========================

            if (Zombie::getObjectsCount() == 0)
            {
                ++waveCount;

                for (int i(waveCount* waveCount + 10); i--;)
                {
                    Zombie* newZombie(
                        Zombie::newEntity(
                            getRandUnder(static_cast<float>(MAP_SIZE)),
                            getRandUnder(static_cast<float>(MAP_SIZE))
                        )
                    );

                    world.addEntity(newZombie);
                }
            }

            world.update();

            if (player && player->getLife() <= 0)
            {
                currentState = GameState::DEAD;
            }
        }

        // =========================
        // CAMERA
        // =========================

        if (player)
        {
            Vec2 p = player->getCoord();

            GameRender::setFocus({ p.x, p.y });
        }

        // =========================
        // RENDER
        // =========================

        window.clear();

        // =========================
        // MAIN MENU
        // =========================

        if (currentState == GameState::MAIN_MENU)
        {
            window.draw(title);

            window.draw(startButton);
            window.draw(startText);

            window.draw(exitButton);
            window.draw(exitText);
        }

        // =========================
        // GAME
        // =========================

        else
        {
            GameRender::clear();

            world.render();

            GameRender::display(&window);

            // =========================
            // PAUSE
            // =========================

            if (currentState == GameState::PAUSED)
            {
                window.draw(pausedText);

                window.draw(restartButton);
                window.draw(restartText);

                window.draw(exitButton);
                window.draw(exitText);
            }

            // =========================
            // DEAD
            // =========================

            if (currentState == GameState::DEAD)
            {
                window.draw(deadText);

                window.draw(restartButton);
                window.draw(restartText);

                window.draw(exitButton);
                window.draw(exitText);
            }
        }

        window.display();
    }

    return 0;
}