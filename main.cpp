#include <SFML/Graphics.hpp>
#include <cmath>
#include <string>

enum class AIDifficulty { Easy, Medium, Hard };

int main()
{
    const int WINNING_SCORE = 5;
    bool gameOver = false;
    bool ballActive = false; // ball only moves when active
    bool inMenu = true;      // start with menu

    sf::RenderWindow window(sf::VideoMode(800, 600), "Pong");
    window.setVerticalSyncEnabled(true);

    sf::Vector2f speed(5.0f, 5.0f);
    float aiSpeed = 10.0f;

    // Paddles
    sf::RectangleShape paddle1({25.0f, 80.0f});
    paddle1.setPosition({0.0f, 250.0f});
    paddle1.setFillColor(sf::Color::White);

    sf::RectangleShape paddle2({25.0f, 80.0f});
    paddle2.setPosition({775.0f, 250.0f});
    paddle2.setFillColor(sf::Color::Red);

    // Ball
    sf::CircleShape ball(10);
    ball.setPosition({390, 290});
    ball.setFillColor(sf::Color::White);

    // Scores
    int score1 = 0;
    int score2 = 0;

    // Font
    sf::Font font;
    if (!font.loadFromFile("./fonts/BoldPixels.ttf"))
        return -1;

    // Score text
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(30);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(350, 10);

    // Game over text
    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(40);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(200, 250);

    // Countdown text
    sf::Text countdownText;
    countdownText.setFont(font);
    countdownText.setCharacterSize(50);
    countdownText.setFillColor(sf::Color::Yellow);
    countdownText.setPosition(370, 250);

    // Menu text
    sf::Text menuText("Select AI Difficulty:\n1 = Easy\n2 = Medium\n3 = Hard\nPress SPACE to Start", font, 30);
    menuText.setPosition(180, 200);

    // Timer
    sf::Clock clock;
    float countdown = 3.0f; // 3 seconds before ball moves

    AIDifficulty aiLevel = AIDifficulty::Medium; // default

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            // Menu input
            if (inMenu && event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Num1) aiLevel = AIDifficulty::Easy;
                if (event.key.code == sf::Keyboard::Num2) aiLevel = AIDifficulty::Medium;
                if (event.key.code == sf::Keyboard::Num3) aiLevel = AIDifficulty::Hard;

                if (event.key.code == sf::Keyboard::Space)
                {
                    // Set AI speed based on difficulty
                    switch (aiLevel)
                    {
                        case AIDifficulty::Easy: aiSpeed = 5.0f; break;
                        case AIDifficulty::Medium: aiSpeed = 10.0f; break;
                        case AIDifficulty::Hard: aiSpeed = 15.0f; break;
                    }
                    inMenu = false;
                    clock.restart();
                    ballActive = false;
                }
            }
        }

        window.clear();

        if (inMenu)
        {
            window.draw(menuText);
            window.display();
            continue; // skip game logic until menu done
        }

        if (!gameOver)
        {
            // Paddle movement
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && paddle1.getPosition().y > 0)
                paddle1.move(0, -10.0f);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) && paddle1.getPosition().y + paddle1.getSize().y < 600)
                paddle1.move(0, 10.0f);

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && paddle2.getPosition().y > 0)
                paddle2.move(0, -10.0f);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && paddle2.getPosition().y + paddle2.getSize().y < 600)
                paddle2.move(0, 10.0f);

            // Countdown logic
            if (!ballActive)
            {
                countdown = 3.0f - clock.getElapsedTime().asSeconds();
                if (countdown <= 0)
                {
                    ballActive = true;
                }
            }

            // Ball movement only if active
            if (ballActive)
            {
                ball.move(speed);

                // Bounce off top/bottom walls
                if (ball.getPosition().y <= 0 || ball.getPosition().y + ball.getRadius() * 2 >= 600)
                    speed.y = -speed.y;

                // Bounce off paddles
                if (ball.getGlobalBounds().intersects(paddle1.getGlobalBounds()) ||
                    ball.getGlobalBounds().intersects(paddle2.getGlobalBounds()))
                {
                    speed.x = -speed.x;
                }

                // Scoring
                if (ball.getPosition().x < 0)
                {
                    score2++;
                    ball.setPosition(390, 290);
                    speed = sf::Vector2f(5.0f, 5.0f);
                    clock.restart();
                    ballActive = false;
                }
                else if (ball.getPosition().x > 800)
                {
                    score1++;
                    ball.setPosition(390, 290);
                    speed = sf::Vector2f(-5.0f, 5.0f);
                    clock.restart();
                    ballActive = false;
                }

                // Check for game over
                if (score1 >= WINNING_SCORE || score2 >= WINNING_SCORE)
                {
                    gameOver = true;
                    if (score1 >= WINNING_SCORE)
                        gameOverText.setString("Game Over!\nPlayer 1 Wins\nPress R to Restart");
                    else
                        gameOverText.setString("Game Over!\nPlayer 2 Wins\nPress R to Restart");
                }
            }

            // AI movement
            float paddleCenter = paddle2.getPosition().y + paddle2.getSize().y / 2;
            float ballCenter = ball.getPosition().y + ball.getRadius();
            float reactionOffset = (aiLevel == AIDifficulty::Easy) ? 30.f :
                                   (aiLevel == AIDifficulty::Medium) ? 10.f : 0.f;

            if (ballCenter > paddleCenter + reactionOffset && paddle2.getPosition().y + paddle2.getSize().y < 600)
                paddle2.move(0, aiSpeed);
            else if (ballCenter < paddleCenter - reactionOffset && paddle2.getPosition().y > 0)
                paddle2.move(0, -aiSpeed);
        }
        else
        {
            // Restart
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
            {
                gameOver = false;
                score1 = 0;
                score2 = 0;
                ball.setPosition(390, 290);
                speed = sf::Vector2f(5.0f, 5.0f);
                clock.restart();
                ballActive = false;
                inMenu = true; // go back to menu
            }
        }

        // Update score text
        scoreText.setString(std::to_string(score1) + "   " + std::to_string(score2));

        // Rendering
        window.draw(paddle1);
        window.draw(paddle2);
        window.draw(ball);
        window.draw(scoreText);

        if (gameOver)
            window.draw(gameOverText);
        else if (!ballActive)
        {
            countdownText.setString(std::to_string((int)std::ceil(countdown)));
            window.draw(countdownText);
        }

        window.display();
    }
}
