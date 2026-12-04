
#include <SFML/Graphics.hpp>

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

// =========================
// CẤU HÌNH GAME
// =========================

const int WIDTH = 40;
const int HEIGHT = 20;

const int CELL_SIZE = 30;

// Kích thước khu vực game
const int GAME_WIDTH = WIDTH * CELL_SIZE;
const int GAME_HEIGHT = HEIGHT * CELL_SIZE;

// Phần hiển thị điểm
const int INFO_HEIGHT = 70;

const int WINDOW_WIDTH = GAME_WIDTH;
const int WINDOW_HEIGHT = GAME_HEIGHT + INFO_HEIGHT;

// =========================
// DIRECTION
// =========================

enum Direction
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

// =========================
// POINT
// =========================

struct Point
{
    int x;
    int y;
};

// =========================
// BIẾN GAME
// =========================

std::vector<Point> snake;

Point food;

Direction dir = RIGHT;

bool gameOver = false;

int score = 0;

// =========================
// TẠO THỨC ĂN
// =========================

void spawnFood()
{
    while (true)
    {
        food.x = std::rand() % WIDTH;
        food.y = std::rand() % HEIGHT;

        bool trung = false;

        for (const Point &p : snake)
        {
            if (p.x == food.x &&
                p.y == food.y)
            {
                trung = true;
                break;
            }
        }

        if (!trung)
            break;
    }
}

// =========================
// KHỞI TẠO GAME
// =========================

void setup()
{
    snake.clear();

    snake.push_back({WIDTH / 2,
                     HEIGHT / 2});

    snake.push_back({WIDTH / 2 - 1,
                     HEIGHT / 2});

    snake.push_back({WIDTH / 2 - 2,
                     HEIGHT / 2});

    dir = RIGHT;

    score = 0;

    gameOver = false;

    spawnFood();
}

// =========================
// XỬ LÝ INPUT
// =========================

void input()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        if (dir != DOWN)
            dir = UP;
    }

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        if (dir != UP)
            dir = DOWN;
    }

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        if (dir != RIGHT)
            dir = LEFT;
    }

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        if (dir != LEFT)
            dir = RIGHT;
    }
}

// =========================
// UPDATE GAME
// =========================

void update()
{
    Point newHead = snake[0];

    // Di chuyển đầu rắn
    if (dir == UP)
    {
        newHead.y--;
    }
    else if (dir == DOWN)
    {
        newHead.y++;
    }
    else if (dir == LEFT)
    {
        newHead.x--;
    }
    else if (dir == RIGHT)
    {
        newHead.x++;
    }

    // =========================
    // VA CHẠM TƯỜNG
    // =========================

    if (newHead.x < 0 ||
        newHead.x >= WIDTH ||
        newHead.y < 0 ||
        newHead.y >= HEIGHT)
    {
        gameOver = true;
        return;
    }

    // =========================
    // VA CHẠM THÂN
    // =========================

    for (const Point &p : snake)
    {
        if (newHead.x == p.x &&
            newHead.y == p.y)
        {
            gameOver = true;
            return;
        }
    }

    // Thêm đầu mới
    snake.insert(
        snake.begin(),
        newHead);

    // =========================
    // ĂN THỨC ĂN
    // =========================

    if (newHead.x == food.x &&
        newHead.y == food.y)
    {
        score += 10;

        spawnFood();
    }
    else
    {
        // Không ăn -> bỏ đuôi
        snake.pop_back();
    }
}

// =========================
// VẼ HÌNH CHỮ NHẬT
// =========================

void drawCell(
    sf::RenderWindow &window,
    int x,
    int y,
    sf::Color color)
{
    sf::RectangleShape rectangle;

    rectangle.setSize(
        sf::Vector2f(
            static_cast<float>(CELL_SIZE - 2),
            static_cast<float>(CELL_SIZE - 2)));

    rectangle.setPosition(
        sf::Vector2f(
            static_cast<float>(x * CELL_SIZE + 1),
            static_cast<float>(y * CELL_SIZE + 1)));

    rectangle.setFillColor(color);

    window.draw(rectangle);
}

// =========================
// VẼ GAME
// =========================

void drawGame(sf::RenderWindow &window)
{
    // =========================
    // NỀN
    // =========================

    window.clear(
        sf::Color(25, 25, 25));

    // =========================
    // VẼ Ô GAME
    // =========================

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            sf::RectangleShape cell;

            cell.setSize(
                sf::Vector2f(
                    static_cast<float>(CELL_SIZE - 1),
                    static_cast<float>(CELL_SIZE - 1)));

            cell.setPosition(
                sf::Vector2f(
                    static_cast<float>(x * CELL_SIZE),
                    static_cast<float>(y * CELL_SIZE)));

            cell.setFillColor(
                sf::Color(35, 35, 35));

            window.draw(cell);
        }
    }

    // =========================
    // VẼ THỨC ĂN
    // =========================

    sf::CircleShape foodShape;

    foodShape.setRadius(
        static_cast<float>(CELL_SIZE / 2 - 3));

    foodShape.setPosition(
        sf::Vector2f(
            static_cast<float>(
                food.x * CELL_SIZE + 3),
            static_cast<float>(
                food.y * CELL_SIZE + 3)));

    foodShape.setFillColor(
        sf::Color::Red);

    window.draw(foodShape);

    // =========================
    // VẼ RẮN
    // =========================

    for (std::size_t i = 0; i < snake.size(); i++)
    {
        if (i == 0)
        {
            // Đầu rắn
            drawCell(
                window,
                snake[i].x,
                snake[i].y,
                sf::Color(50, 220, 80));
        }
        else
        {
            // Thân rắn
            drawCell(
                window,
                snake[i].x,
                snake[i].y,
                sf::Color(30, 160, 60));
        }
    }

    // =========================
    // KHU VỰC SCORE
    // =========================

    sf::RectangleShape infoBackground;

    infoBackground.setSize(
        sf::Vector2f(
            static_cast<float>(WINDOW_WIDTH),
            static_cast<float>(INFO_HEIGHT)));

    infoBackground.setPosition(
        sf::Vector2f(
            0.f,
            static_cast<float>(GAME_HEIGHT)));

    infoBackground.setFillColor(
        sf::Color(15, 15, 15));

    window.draw(infoBackground);

    // =========================
    // SCORE
    // =========================
    //
    // Không dùng font.ttf.
    // Ta dùng title của cửa sổ để hiển thị score.
    //
    // Nếu muốn score nằm trực tiếp trong cửa sổ,
    // có thể dùng font hệ thống của macOS.

    window.display();
}

// =========================
// MAIN
// =========================

int main()
{
    std::srand(
        static_cast<unsigned int>(
            std::time(nullptr)));

    // =========================
    // TẠO CỬA SỔ
    // =========================

    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(WINDOW_WIDTH),
                       static_cast<unsigned int>(WINDOW_HEIGHT)}),
        "Snake Game");

    window.setFramerateLimit(60);

    // =========================
    // KHỞI TẠO GAME
    // =========================

    setup();

    // =========================
    // CLOCK
    // =========================

    sf::Clock clock;

    const float MOVE_TIME = 0.10f;

    // =========================
    // GAME LOOP
    // =========================

    while (window.isOpen())
    {
        // =========================
        // XỬ LÝ WINDOW EVENT
        // =========================

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // ESC để thoát
            if (const auto *key =
                    event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code ==
                    sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
            }
        }

        // =========================
        // INPUT
        // =========================

        if (!gameOver)
        {
            input();
        }

        // =========================
        // UPDATE THEO THỜI GIAN
        // =========================

        if (!gameOver &&
            clock.getElapsedTime().asSeconds() >= MOVE_TIME)
        {
            update();

            clock.restart();
        }

        // =========================
        // VẼ
        // =========================

        drawGame(window);

        // =========================
        // GAME OVER
        // =========================

        if (gameOver)
        {
            window.setTitle(
                "GAME OVER - Score: " + std::to_string(score));
        }
        else
        {
            window.setTitle(
                "Snake - Score: " + std::to_string(score));
        }
    }

    return 0;
}