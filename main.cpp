#include <SFML/Graphics.hpp>
#include <deque>
#include <cstdlib>
#include <ctime>
#include <string>
#include <cmath>

const int CELL_SIZE = 24;
const int GRID_SIZE = 20;
const int WINDOW_SIZE = CELL_SIZE * GRID_SIZE;

enum Direction { UP, DOWN, LEFT, RIGHT };
enum GameState { MENU, PLAYING, GAME_OVER };

int main() {
    sf::RenderWindow window(sf::VideoMode({WINDOW_SIZE, WINDOW_SIZE}), "Snake Pro");

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // ===== GAME STATE =====
    GameState state = MENU;

    // ===== SNAKE =====
    std::deque<sf::Vector2i> snake;
    Direction dir = RIGHT;

    // ===== FOOD =====
    sf::Vector2i food;

    // ===== TIMING =====
    sf::Clock clock;
    float timer = 0.f;
    float delay = 0.12f;

    // ===== SCORE =====
    int score = 0;
    int highScore = 0;

    // ===== FONT =====
    sf::Font font;
    font.openFromFile("C:/Windows/Fonts/arial.ttf");

    auto resetGame = [&]() {
        snake = { {10,10}, {9,10}, {8,10} };
        dir = RIGHT;
        food = { rand() % GRID_SIZE, rand() % GRID_SIZE };
        score = 0;
        delay = 0.12f;
        timer = 0;
    };

    resetGame();

    // ===== MAIN LOOP =====
    while (window.isOpen()) {
        float delta = clock.restart().asSeconds();
        timer += delta;

        // EVENTS
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // ===== INPUT =====
        if (state == MENU) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
                resetGame();
                state = PLAYING;
            }
        }

        if (state == PLAYING) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && dir != DOWN) dir = UP;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) && dir != UP) dir = DOWN;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && dir != RIGHT) dir = LEFT;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) && dir != LEFT) dir = RIGHT;
        }

        if (state == GAME_OVER) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
                resetGame();
                state = PLAYING;
            }
        }

        // ===== GAME LOGIC =====
        if (state == PLAYING && timer > delay) {
            timer = 0;

            sf::Vector2i head = snake.front();

            if (dir == UP) head.y--;
            if (dir == DOWN) head.y++;
            if (dir == LEFT) head.x--;
            if (dir == RIGHT) head.x++;

            // WRAP AROUND
            if (head.x < 0) head.x = GRID_SIZE - 1;
            if (head.x >= GRID_SIZE) head.x = 0;
            if (head.y < 0) head.y = GRID_SIZE - 1;
            if (head.y >= GRID_SIZE) head.y = 0;

            // SELF COLLISION
            for (auto& s : snake) {
                if (s == head) {
                    state = GAME_OVER;
                    if (score > highScore) highScore = score;
                }
            }

            snake.push_front(head);

            // FOOD
            if (head == food) {
                score++;
                food = { rand() % GRID_SIZE, rand() % GRID_SIZE };

                // SPEED UP (mobile feel)
                if (delay > 0.05f)
                    delay -= 0.005f;
            } else {
                snake.pop_back();
            }
        }

        // ===== DRAW =====
        window.clear(sf::Color(15, 15, 15));

        // GRID
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                sf::RectangleShape cell({CELL_SIZE - 1.f, CELL_SIZE - 1.f});
                cell.setPosition({i * CELL_SIZE, j * CELL_SIZE});
                cell.setFillColor(sf::Color(25, 25, 25));
                window.draw(cell);
            }
        }

        // ===== DRAW FOOD (animated 🍎) =====
        float pulse = std::sin(clock.getElapsedTime().asSeconds() * 6) * 2.f;

        sf::CircleShape apple(CELL_SIZE / 2 - 3 + pulse);
        apple.setFillColor(sf::Color(220, 40, 40));
        apple.setPosition({
            static_cast<float>(food.x * CELL_SIZE + 3),
            static_cast<float>(food.y * CELL_SIZE + 3)
        });
        window.draw(apple);

        // ===== DRAW SNAKE =====
        for (size_t i = 0; i < snake.size(); i++) {
            sf::RectangleShape part({CELL_SIZE - 4.f, CELL_SIZE - 4.f});

            if (i == 0)
                part.setFillColor(sf::Color(0, 255, 120)); // head
            else
                part.setFillColor(sf::Color(0, 180, 80));  // body

            part.setPosition({
                static_cast<float>(snake[i].x * CELL_SIZE + 2),
                static_cast<float>(snake[i].y * CELL_SIZE + 2)
            });

            window.draw(part);
        }

        // ===== UI =====
        if (font.getInfo().family != "") {

            if (state == MENU) {
                sf::Text title(font);
                title.setString("SNAKE PRO");
                title.setCharacterSize(36);
                title.setPosition({WINDOW_SIZE / 4.f, WINDOW_SIZE / 3.f});
                window.draw(title);

                sf::Text start(font);
                start.setString("Press ENTER to Start");
                start.setCharacterSize(18);
                start.setPosition({WINDOW_SIZE / 5.f, WINDOW_SIZE / 2.f});
                window.draw(start);
            }

            if (state == PLAYING) {
                sf::Text scoreText(font);
                scoreText.setString("Score: " + std::to_string(score));
                scoreText.setCharacterSize(18);
                scoreText.setPosition({5, 5});
                window.draw(scoreText);
            }

            if (state == GAME_OVER) {
                sf::Text over(font);
                over.setString("GAME OVER");
                over.setCharacterSize(30);
                over.setPosition({WINDOW_SIZE / 4.f, WINDOW_SIZE / 3.f});
                over.setFillColor(sf::Color::Red);
                window.draw(over);

                sf::Text info(font);
                info.setString("Score: " + std::to_string(score) +
                               "\nHigh Score: " + std::to_string(highScore) +
                               "\nPress R to Restart");
                info.setCharacterSize(18);
                info.setPosition({WINDOW_SIZE / 5.f, WINDOW_SIZE / 2.f});
                window.draw(info);
            }
        }

        window.display();
    }
}