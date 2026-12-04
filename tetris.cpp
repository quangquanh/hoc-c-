#include <SFML/Graphics.hpp>

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <optional>
#include <vector>

// ============================================================
// CẤU HÌNH
// ============================================================

const int BOARD_WIDTH = 10;
const int BOARD_HEIGHT = 20;

const int CELL_SIZE = 30;

const int WINDOW_WIDTH = 720;
const int WINDOW_HEIGHT = 720;

const int BOARD_X = 40;
const int BOARD_Y = 40;

// ============================================================
// MÀU SẮC
// ============================================================

const sf::Color BACKGROUND_COLOR(20, 20, 30);
const sf::Color BOARD_COLOR(30, 30, 40);
const sf::Color GRID_COLOR(60, 60, 70);

const sf::Color TEXT_COLOR(240, 240, 240);

const sf::Color COLORS[] =
    {
        sf::Color(0, 240, 240), // I - Cyan
        sf::Color(160, 0, 240), // T - Purple
        sf::Color(240, 240, 0), // O - Yellow
        sf::Color(0, 220, 0),   // S - Green
        sf::Color(240, 0, 0),   // Z - Red
        sf::Color(240, 160, 0), // L - Orange
        sf::Color(0, 100, 240)  // J - Blue
};

// ============================================================
// CÁC KHỐI TETROMINO
// Mỗi khối nằm trong ma trận 4x4
// ============================================================

const std::string BLOCKS[7] =
    {
        "..X...X...X...X.", // I

        "..X..XX...X.....", // T

        ".....XX..XX.....", // O

        "..X..XX..X......", // S

        ".X...XX...X.....", // Z

        ".X...X...XX.....", // L

        "..X...X..XX....." // J
};

// ============================================================
// CẤU TRÚC PIECE
// ============================================================

struct Piece
{
    int type;
    int rotation;
    int x;
    int y;
};

// ============================================================
// BOARD
// 0 = ô trống
// 1..7 = các loại block
// ============================================================

int board[BOARD_HEIGHT][BOARD_WIDTH];

// ============================================================
// BIẾN GAME
// ============================================================

Piece currentPiece;
Piece nextPiece;

int score = 0;
int lines = 0;
int level = 1;

bool gameOver = false;
bool paused = false;

// ============================================================
// HÀM RESET BOARD
// ============================================================

void clearBoard()
{
    for (int y = 0; y < BOARD_HEIGHT; y++)
    {
        for (int x = 0; x < BOARD_WIDTH; x++)
        {
            board[y][x] = 0;
        }
    }
}

// ============================================================
// LẤY Ô CỦA PIECE SAU KHI XOAY
// ============================================================

bool getBlockPosition(
    const Piece &piece,
    int index,
    int &blockX,
    int &blockY)
{
    int x = index % 4;
    int y = index / 4;

    int rx = x;
    int ry = y;

    // Xoay 90 độ clockwise
    for (int r = 0; r < piece.rotation; r++)
    {
        int newX = 3 - ry;
        int newY = rx;

        rx = newX;
        ry = newY;
    }

    blockX = piece.x + rx;
    blockY = piece.y + ry;

    return true;
}

// ============================================================
// KIỂM TRA PIECE CÓ HỢP LỆ KHÔNG
// ============================================================

bool isValidPosition(const Piece &piece)
{
    for (int i = 0; i < 16; i++)
    {
        if (BLOCKS[piece.type][i] != 'X')
            continue;

        int x;
        int y;

        getBlockPosition(piece, i, x, y);

        // Ra ngoài trái/phải
        if (x < 0 || x >= BOARD_WIDTH)
            return false;

        // Ra ngoài đáy
        if (y >= BOARD_HEIGHT)
            return false;

        // Có thể nằm phía trên board
        if (y < 0)
            continue;

        // Đụng block khác
        if (board[y][x] != 0)
            return false;
    }

    return true;
}

// ============================================================
// TẠO PIECE MỚI
// ============================================================

Piece createPiece(int type)
{
    Piece piece;

    piece.type = type;
    piece.rotation = 0;
    piece.x = BOARD_WIDTH / 2 - 2;
    piece.y = 0;

    return piece;
}

// ============================================================
// RANDOM PIECE
// ============================================================

Piece randomPiece()
{
    int type = std::rand() % 7;

    return createPiece(type);
}

// ============================================================
// ĐẶT PIECE VÀO BOARD
// ============================================================

void placePiece(const Piece &piece)
{
    for (int i = 0; i < 16; i++)
    {
        if (BLOCKS[piece.type][i] != 'X')
            continue;

        int x;
        int y;

        getBlockPosition(piece, i, x, y);

        if (x >= 0 && x < BOARD_WIDTH &&
            y >= 0 && y < BOARD_HEIGHT)
        {
            board[y][x] = piece.type + 1;
        }
    }
}

// ============================================================
// XÓA CÁC DÒNG ĐẦY
// ============================================================

int clearLines()
{
    int cleared = 0;

    for (int y = BOARD_HEIGHT - 1; y >= 0; y--)
    {
        bool full = true;

        for (int x = 0; x < BOARD_WIDTH; x++)
        {
            if (board[y][x] == 0)
            {
                full = false;
                break;
            }
        }

        if (full)
        {
            cleared++;

            // Đẩy tất cả dòng phía trên xuống
            for (int row = y; row > 0; row--)
            {
                for (int x = 0; x < BOARD_WIDTH; x++)
                {
                    board[row][x] = board[row - 1][x];
                }
            }

            // Dòng trên cùng thành rỗng
            for (int x = 0; x < BOARD_WIDTH; x++)
            {
                board[0][x] = 0;
            }

            // Kiểm tra lại cùng dòng
            y++;
        }
    }

    return cleared;
}

// ============================================================
// TÍNH SCORE
// ============================================================

void updateScore(int cleared)
{
    if (cleared == 1)
        score += 100 * level;

    else if (cleared == 2)
        score += 300 * level;

    else if (cleared == 3)
        score += 500 * level;

    else if (cleared == 4)
        score += 800 * level;

    lines += cleared;

    level = lines / 10 + 1;
}

// ============================================================
// ĐẶT PIECE TIẾP THEO
// ============================================================

void spawnPiece()
{
    currentPiece = nextPiece;
    currentPiece.x = BOARD_WIDTH / 2 - 2;
    currentPiece.y = 0;
    currentPiece.rotation = 0;

    nextPiece = randomPiece();

    if (!isValidPosition(currentPiece))
    {
        gameOver = true;
    }
}

// ============================================================
// DROP PIECE
// ============================================================

void dropPiece()
{
    Piece test = currentPiece;

    test.y++;

    if (isValidPosition(test))
    {
        currentPiece = test;
    }
    else
    {
        placePiece(currentPiece);

        int cleared = clearLines();

        updateScore(cleared);

        spawnPiece();
    }
}

// ============================================================
// DI CHUYỂN TRÁI
// ============================================================

void moveLeft()
{
    Piece test = currentPiece;

    test.x--;

    if (isValidPosition(test))
    {
        currentPiece = test;
    }
}

// ============================================================
// DI CHUYỂN PHẢI
// ============================================================

void moveRight()
{
    Piece test = currentPiece;

    test.x++;

    if (isValidPosition(test))
    {
        currentPiece = test;
    }
}

// ============================================================
// XOAY PIECE
// ============================================================

void rotatePiece()
{
    Piece test = currentPiece;

    test.rotation = (test.rotation + 1) % 4;

    if (isValidPosition(test))
    {
        currentPiece = test;
        return;
    }

    // Thử dịch trái/phải một chút để xoay gần tường
    test.x--;

    if (isValidPosition(test))
    {
        currentPiece = test;
        return;
    }

    test.x += 2;

    if (isValidPosition(test))
    {
        currentPiece = test;
    }
}

// ============================================================
// HARD DROP
// ============================================================

void hardDrop()
{
    int distance = 0;

    while (true)
    {
        Piece test = currentPiece;

        test.y++;

        if (!isValidPosition(test))
            break;

        currentPiece = test;
        distance++;
    }

    score += distance * 2;

    dropPiece();
}

// ============================================================
// GHOST PIECE
// ============================================================

Piece getGhostPiece()
{
    Piece ghost = currentPiece;

    while (true)
    {
        Piece test = ghost;

        test.y++;

        if (!isValidPosition(test))
            break;

        ghost = test;
    }

    return ghost;
}

// ============================================================
// VẼ HÌNH CHỮ NHẬT
// ============================================================

void drawCell(
    sf::RenderWindow &window,
    int x,
    int y,
    sf::Color color,
    bool outline = false)
{
    sf::RectangleShape rectangle;

    rectangle.setSize(
        sf::Vector2f(
            static_cast<float>(CELL_SIZE - 2),
            static_cast<float>(CELL_SIZE - 2)));

    rectangle.setPosition(
        sf::Vector2f(
            static_cast<float>(BOARD_X + x * CELL_SIZE + 1),
            static_cast<float>(BOARD_Y + y * CELL_SIZE + 1)));

    rectangle.setFillColor(color);

    if (outline)
    {
        rectangle.setFillColor(
            sf::Color(
                color.r,
                color.g,
                color.b,
                80));

        rectangle.setOutlineThickness(2);
        rectangle.setOutlineColor(color);
    }

    window.draw(rectangle);
}

// ============================================================
// VẼ BOARD
// ============================================================

void drawBoard(sf::RenderWindow &window)
{
    // Nền board
    sf::RectangleShape boardBackground;

    boardBackground.setSize(
        sf::Vector2f(
            static_cast<float>(BOARD_WIDTH * CELL_SIZE),
            static_cast<float>(BOARD_HEIGHT * CELL_SIZE)));

    boardBackground.setPosition(
        sf::Vector2f(
            static_cast<float>(BOARD_X),
            static_cast<float>(BOARD_Y)));

    boardBackground.setFillColor(BOARD_COLOR);

    window.draw(boardBackground);

    // Grid
    for (int y = 0; y < BOARD_HEIGHT; y++)
    {
        for (int x = 0; x < BOARD_WIDTH; x++)
        {
            if (board[y][x] != 0)
            {
                int colorIndex = board[y][x] - 1;

                drawCell(
                    window,
                    x,
                    y,
                    COLORS[colorIndex]);
            }
            else
            {
                sf::RectangleShape gridCell;

                gridCell.setSize(
                    sf::Vector2f(
                        static_cast<float>(CELL_SIZE - 1),
                        static_cast<float>(CELL_SIZE - 1)));

                gridCell.setPosition(
                    sf::Vector2f(
                        static_cast<float>(BOARD_X + x * CELL_SIZE),
                        static_cast<float>(BOARD_Y + y * CELL_SIZE)));

                gridCell.setFillColor(sf::Color::Transparent);

                gridCell.setOutlineThickness(1);
                gridCell.setOutlineColor(GRID_COLOR);

                window.draw(gridCell);
            }
        }
    }
}

// ============================================================
// VẼ PIECE
// ============================================================

void drawPiece(
    sf::RenderWindow &window,
    const Piece &piece,
    bool ghost = false)
{
    sf::Color color = COLORS[piece.type];

    for (int i = 0; i < 16; i++)
    {
        if (BLOCKS[piece.type][i] != 'X')
            continue;

        int x;
        int y;

        getBlockPosition(piece, i, x, y);

        if (x < 0 || x >= BOARD_WIDTH ||
            y < 0 || y >= BOARD_HEIGHT)
            continue;

        if (ghost)
        {
            drawCell(window, x, y, color, true);
        }
        else
        {
            drawCell(window, x, y, color);
        }
    }
}

// ============================================================
// VẼ PIECE TIẾP THEO
// ============================================================

void drawNextPiece(
    sf::RenderWindow &window,
    const sf::Font &font)
{
    sf::Text title(
        font,
        "NEXT",
        26);

    title.setFillColor(TEXT_COLOR);

    title.setPosition(
        sf::Vector2f(380.f, 80.f));

    window.draw(title);

    Piece preview = nextPiece;

    preview.x = 13;
    preview.y = 5;

    for (int i = 0; i < 16; i++)
    {
        if (BLOCKS[preview.type][i] != 'X')
            continue;

        int x;
        int y;

        getBlockPosition(preview, i, x, y);

        // Khu vực preview riêng
        sf::RectangleShape rectangle;

        rectangle.setSize(
            sf::Vector2f(28.f, 28.f));

        rectangle.setPosition(
            sf::Vector2f(
                400.f + (x - 13) * 30.f,
                130.f + (y - 5) * 30.f));

        rectangle.setFillColor(
            COLORS[preview.type]);

        window.draw(rectangle);
    }
}

// ============================================================
// VẼ TEXT
// ============================================================

void drawGameInfo(
    sf::RenderWindow &window,
    const sf::Font &font)
{
    sf::Text scoreText(
        font,
        "SCORE: " + std::to_string(score),
        24);

    scoreText.setFillColor(TEXT_COLOR);

    scoreText.setPosition(
        sf::Vector2f(380.f, 270.f));

    window.draw(scoreText);

    sf::Text linesText(
        font,
        "LINES: " + std::to_string(lines),
        24);

    linesText.setFillColor(TEXT_COLOR);

    linesText.setPosition(
        sf::Vector2f(380.f, 310.f));

    window.draw(linesText);

    sf::Text levelText(
        font,
        "LEVEL: " + std::to_string(level),
        24);

    levelText.setFillColor(TEXT_COLOR);

    levelText.setPosition(
        sf::Vector2f(380.f, 350.f));

    window.draw(levelText);

    sf::Text controls(
        font,
        "CONTROLS",
        24);

    controls.setFillColor(TEXT_COLOR);

    controls.setPosition(
        sf::Vector2f(380.f, 430.f));

    window.draw(controls);

    sf::Text controlText(
        font,
        "A / D  : Move\n"
        "W / UP : Rotate\n"
        "S / DOWN : Soft Drop\n"
        "SPACE : Hard Drop\n"
        "P : Pause\n"
        "ESC : Menu",
        18);

    controlText.setFillColor(
        sf::Color(200, 200, 200));

    controlText.setPosition(
        sf::Vector2f(380.f, 470.f));

    window.draw(controlText);
}

// ============================================================
// VẼ PAUSE
// ============================================================

void drawPause(
    sf::RenderWindow &window,
    const sf::Font &font)
{
    sf::RectangleShape overlay;

    overlay.setSize(
        sf::Vector2f(
            static_cast<float>(WINDOW_WIDTH),
            static_cast<float>(WINDOW_HEIGHT)));

    overlay.setFillColor(
        sf::Color(0, 0, 0, 160));

    window.draw(overlay);

    sf::Text text(
        font,
        "PAUSED",
        50);

    text.setFillColor(sf::Color::White);

    sf::FloatRect bounds = text.getLocalBounds();

    text.setOrigin(
        sf::Vector2f(
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f));

    text.setPosition(
        sf::Vector2f(
            WINDOW_WIDTH / 2.f,
            WINDOW_HEIGHT / 2.f));

    window.draw(text);
}

// ============================================================
// VẼ GAME OVER
// ============================================================

void drawGameOver(
    sf::RenderWindow &window,
    const sf::Font &font)
{
    sf::RectangleShape overlay;

    overlay.setSize(
        sf::Vector2f(
            static_cast<float>(WINDOW_WIDTH),
            static_cast<float>(WINDOW_HEIGHT)));

    overlay.setFillColor(
        sf::Color(0, 0, 0, 190));

    window.draw(overlay);

    sf::Text gameOverText(
        font,
        "GAME OVER",
        50);

    gameOverText.setFillColor(
        sf::Color::Red);

    sf::FloatRect bounds =
        gameOverText.getLocalBounds();

    gameOverText.setOrigin(
        sf::Vector2f(
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f));

    gameOverText.setPosition(
        sf::Vector2f(
            WINDOW_WIDTH / 2.f,
            280.f));

    window.draw(gameOverText);

    sf::Text scoreText(
        font,
        "Score: " + std::to_string(score),
        28);

    scoreText.setFillColor(TEXT_COLOR);

    bounds = scoreText.getLocalBounds();

    scoreText.setOrigin(
        sf::Vector2f(
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f));

    scoreText.setPosition(
        sf::Vector2f(
            WINDOW_WIDTH / 2.f,
            350.f));

    window.draw(scoreText);

    sf::Text restartText(
        font,
        "Press R to Restart",
        24);

    restartText.setFillColor(TEXT_COLOR);

    bounds = restartText.getLocalBounds();

    restartText.setOrigin(
        sf::Vector2f(
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f));

    restartText.setPosition(
        sf::Vector2f(
            WINDOW_WIDTH / 2.f,
            420.f));

    window.draw(restartText);

    sf::Text menuText(
        font,
        "Press ESC for Menu",
        20);

    menuText.setFillColor(
        sf::Color(180, 180, 180));

    bounds = menuText.getLocalBounds();

    menuText.setOrigin(
        sf::Vector2f(
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f));

    menuText.setPosition(
        sf::Vector2f(
            WINDOW_WIDTH / 2.f,
            460.f));

    window.draw(menuText);
}

// ============================================================
// RESET GAME
// ============================================================

void resetGame()
{
    clearBoard();

    score = 0;
    lines = 0;
    level = 1;

    gameOver = false;
    paused = false;

    currentPiece = randomPiece();
    nextPiece = randomPiece();

    currentPiece.x = BOARD_WIDTH / 2 - 2;
    currentPiece.y = 0;
    currentPiece.rotation = 0;
}

// ============================================================
// LOAD FONT
//
// Không cần font.ttf nữa.
// Thử lần lượt các font có sẵn trên macOS.
// ============================================================

bool loadMacFont(sf::Font &font)
{
    const std::vector<std::string> fontPaths =
        {
            // macOS - Arial
            "/System/Library/Fonts/Supplemental/Arial.ttf",

            // macOS - Helvetica
            "/System/Library/Fonts/Helvetica.ttc",

            // macOS - SF Pro
            "/System/Library/Fonts/SFNS.ttf",

            // macOS - Menlo
            "/System/Library/Fonts/Menlo.ttc",

            // Một số đường dẫn Homebrew / font hệ thống
            "/Library/Fonts/Arial.ttf",
            "/Library/Fonts/Arial Unicode.ttf"};

    for (const std::string &path : fontPaths)
    {
        if (font.openFromFile(path))
        {
            std::cout
                << "Font loaded: "
                << path
                << std::endl;

            return true;
        }
    }

    return false;
}

// ============================================================
// MENU
// ============================================================

enum class GameState
{
    MENU,
    PLAYING
};

// ============================================================
// MAIN
// ============================================================

int main()
{
    std::srand(
        static_cast<unsigned int>(
            std::time(nullptr)));

    // --------------------------------------------------------
    // LOAD FONT
    // --------------------------------------------------------

    sf::Font font;

    if (!loadMacFont(font))
    {
        std::cerr
            << "ERROR: Cannot find a usable macOS font."
            << std::endl;

        return 1;
    }

    // --------------------------------------------------------
    // TẠO WINDOW
    // --------------------------------------------------------

    sf::RenderWindow window(
        sf::VideoMode(
            {WINDOW_WIDTH,
             WINDOW_HEIGHT}),
        "Tetris - SFML 3");

    window.setFramerateLimit(60);

    GameState state = GameState::MENU;

    // --------------------------------------------------------
    // CLOCK
    // --------------------------------------------------------

    sf::Clock clock;

    float fallTimer = 0.f;

    // ========================================================
    // GAME LOOP
    // ========================================================

    while (window.isOpen())
    {
        // ====================================================
        // EVENTS
        // ====================================================

        while (const std::optional event =
                   window.pollEvent())
        {
            // ------------------------------------------------
            // CLOSE WINDOW
            // ------------------------------------------------

            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // ------------------------------------------------
            // KEYBOARD
            // ------------------------------------------------

            if (const auto *key =
                    event->getIf<sf::Event::KeyPressed>())
            {
                // =================================================
                // MENU
                // =================================================

                if (state == GameState::MENU)
                {
                    if (key->code ==
                            sf::Keyboard::Key::Enter ||
                        key->code ==
                            sf::Keyboard::Key::Space)
                    {
                        resetGame();

                        state = GameState::PLAYING;

                        clock.restart();
                        fallTimer = 0.f;
                    }

                    if (key->code ==
                        sf::Keyboard::Key::Escape)
                    {
                        window.close();
                    }
                }

                // =================================================
                // PLAYING
                // =================================================

                else
                {
                    // ---------------------------------------------
                    // GAME OVER
                    // ---------------------------------------------

                    if (gameOver)
                    {
                        if (key->code ==
                            sf::Keyboard::Key::R)
                        {
                            resetGame();

                            clock.restart();
                            fallTimer = 0.f;
                        }

                        if (key->code ==
                            sf::Keyboard::Key::Escape)
                        {
                            state = GameState::MENU;
                        }
                    }

                    // ---------------------------------------------
                    // NORMAL GAME
                    // ---------------------------------------------

                    else
                    {
                        if (key->code ==
                            sf::Keyboard::Key::Escape)
                        {
                            state = GameState::MENU;
                        }

                        if (key->code ==
                            sf::Keyboard::Key::P)
                        {
                            paused = !paused;

                            clock.restart();
                        }

                        if (!paused)
                        {
                            if (key->code ==
                                    sf::Keyboard::Key::A ||
                                key->code ==
                                    sf::Keyboard::Key::Left)
                            {
                                moveLeft();
                            }

                            if (key->code ==
                                    sf::Keyboard::Key::D ||
                                key->code ==
                                    sf::Keyboard::Key::Right)
                            {
                                moveRight();
                            }

                            if (key->code ==
                                    sf::Keyboard::Key::W ||
                                key->code ==
                                    sf::Keyboard::Key::Up)
                            {
                                rotatePiece();
                            }

                            if (key->code ==
                                    sf::Keyboard::Key::S ||
                                key->code ==
                                    sf::Keyboard::Key::Down)
                            {
                                dropPiece();
                            }

                            if (key->code ==
                                sf::Keyboard::Key::Space)
                            {
                                hardDrop();
                            }
                        }
                    }
                }
            }
        }

        // ========================================================
        // UPDATE
        // ========================================================

        if (state == GameState::PLAYING &&
            !paused &&
            !gameOver)
        {
            float deltaTime =
                clock.restart().asSeconds();

            fallTimer += deltaTime;

            // Level càng cao -> rơi càng nhanh
            float fallSpeed =
                0.8f - (level - 1) * 0.06f;

            if (fallSpeed < 0.08f)
                fallSpeed = 0.08f;

            if (fallTimer >= fallSpeed)
            {
                fallTimer = 0.f;

                dropPiece();
            }
        }
        else
        {
            clock.restart();
        }

        // ========================================================
        // DRAW
        // ========================================================

        window.clear(BACKGROUND_COLOR);

        // ========================================================
        // MENU
        // ========================================================

        if (state == GameState::MENU)
        {
            // -----------------------------------------------
            // TITLE
            // -----------------------------------------------

            sf::Text title(
                font,
                "TETRIS",
                80);

            title.setFillColor(
                sf::Color(0, 220, 240));

            sf::FloatRect titleBounds =
                title.getLocalBounds();

            title.setOrigin(
                sf::Vector2f(
                    titleBounds.position.x +
                        titleBounds.size.x / 2.f,

                    titleBounds.position.y +
                        titleBounds.size.y / 2.f));

            title.setPosition(
                sf::Vector2f(
                    WINDOW_WIDTH / 2.f,
                    160.f));

            window.draw(title);

            // -----------------------------------------------
            // PLAY BUTTON
            // -----------------------------------------------

            sf::RectangleShape playButton;

            playButton.setSize(
                sf::Vector2f(
                    250.f,
                    70.f));

            playButton.setPosition(
                sf::Vector2f(
                    235.f,
                    300.f));

            playButton.setFillColor(
                sf::Color(50, 50, 70));

            playButton.setOutlineThickness(3);

            playButton.setOutlineColor(
                sf::Color(100, 100, 130));

            // Mouse hover
            sf::Vector2i mousePosition =
                sf::Mouse::getPosition(window);

            if (mousePosition.x >= 235 &&
                mousePosition.x <= 485 &&
                mousePosition.y >= 300 &&
                mousePosition.y <= 370)
            {
                playButton.setFillColor(
                    sf::Color(70, 70, 100));
            }

            window.draw(playButton);

            sf::Text playText(
                font,
                "PLAY",
                32);

            playText.setFillColor(TEXT_COLOR);

            sf::FloatRect playBounds =
                playText.getLocalBounds();

            playText.setOrigin(
                sf::Vector2f(
                    playBounds.position.x +
                        playBounds.size.x / 2.f,

                    playBounds.position.y +
                        playBounds.size.y / 2.f));

            playText.setPosition(
                sf::Vector2f(
                    360.f,
                    335.f));

            window.draw(playText);

            // -----------------------------------------------
            // QUIT BUTTON
            // -----------------------------------------------

            sf::RectangleShape quitButton;

            quitButton.setSize(
                sf::Vector2f(
                    250.f,
                    70.f));

            quitButton.setPosition(
                sf::Vector2f(
                    235.f,
                    400.f));

            quitButton.setFillColor(
                sf::Color(50, 50, 70));

            quitButton.setOutlineThickness(3);

            quitButton.setOutlineColor(
                sf::Color(100, 100, 130));

            if (mousePosition.x >= 235 &&
                mousePosition.x <= 485 &&
                mousePosition.y >= 400 &&
                mousePosition.y <= 470)
            {
                quitButton.setFillColor(
                    sf::Color(100, 50, 50));
            }

            window.draw(quitButton);

            sf::Text quitText(
                font,
                "QUIT",
                32);

            quitText.setFillColor(TEXT_COLOR);

            sf::FloatRect quitBounds =
                quitText.getLocalBounds();

            quitText.setOrigin(
                sf::Vector2f(
                    quitBounds.position.x +
                        quitBounds.size.x / 2.f,

                    quitBounds.position.y +
                        quitBounds.size.y / 2.f));

            quitText.setPosition(
                sf::Vector2f(
                    360.f,
                    435.f));

            window.draw(quitText);

            // -----------------------------------------------
            // HƯỚNG DẪN
            // -----------------------------------------------

            sf::Text instruction(
                font,
                "Press ENTER to Play",
                20);

            instruction.setFillColor(
                sf::Color(170, 170, 170));

            sf::FloatRect instructionBounds =
                instruction.getLocalBounds();

            instruction.setOrigin(
                sf::Vector2f(
                    instructionBounds.position.x +
                        instructionBounds.size.x / 2.f,

                    instructionBounds.position.y +
                        instructionBounds.size.y / 2.f));

            instruction.setPosition(
                sf::Vector2f(
                    WINDOW_WIDTH / 2.f,
                    550.f));

            window.draw(instruction);

            // ------------------------------------------------
            // CLICK PLAY / QUIT
            // ------------------------------------------------

            while (const std::optional event =
                       window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                {
                    window.close();
                }

                if (const auto *mouse =
                        event->getIf<
                            sf::Event::MouseButtonPressed>())
                {
                    if (mouse->button ==
                        sf::Mouse::Button::Left)
                    {
                        int mx = mouse->position.x;
                        int my = mouse->position.y;

                        // PLAY
                        if (mx >= 235 &&
                            mx <= 485 &&
                            my >= 300 &&
                            my <= 370)
                        {
                            resetGame();

                            state = GameState::PLAYING;

                            clock.restart();
                            fallTimer = 0.f;
                        }

                        // QUIT
                        if (mx >= 235 &&
                            mx <= 485 &&
                            my >= 400 &&
                            my <= 470)
                        {
                            window.close();
                        }
                    }
                }
            }
        }

        // ========================================================
        // PLAYING
        // ========================================================

        else
        {
            drawBoard(window);

            // Ghost piece
            if (!gameOver)
            {
                Piece ghost = getGhostPiece();

                if (ghost.y != currentPiece.y)
                {
                    drawPiece(
                        window,
                        ghost,
                        true);
                }
            }

            // Current piece
            if (!gameOver)
            {
                drawPiece(
                    window,
                    currentPiece);
            }

            // Next piece
            drawNextPiece(
                window,
                font);

            // Information
            drawGameInfo(
                window,
                font);

            // Pause
            if (paused)
            {
                drawPause(
                    window,
                    font);
            }

            // Game Over
            if (gameOver)
            {
                drawGameOver(
                    window,
                    font);
            }
        }

        // ========================================================
        // DISPLAY
        // ========================================================

        window.display();
    }

    return 0;
}