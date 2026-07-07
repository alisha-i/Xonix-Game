#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <time.h>
#include <cmath>
#include <cstdlib>
#include <string>
#include <cstring>
#include <fstream>
#include <iostream>

using namespace sf;
using namespace std;

const int M = 25;
const int N = 40;

int grid[M][N] = {0};
int ts = 18; // tile size
int Extra_Height = 100;

struct Enemy
{
    float x, y, dx, dy;

    Enemy()
    {
        int gx, gy;
        do
        {
            gx = 2 + rand() % (N - 4);
            gy = 2 + rand() % (M - 4);
        } while (grid[gy][gx] != 0);

        x = gx * ts;
        y = gy * ts;

        dx = rand() % 3 - 1.f;
        dy = rand() % 3 - 1.f;
    }

    void move()
    {
        x += dx;
        if (grid[int(y) / ts][int(x) / ts] == 1)
        {
            dx = -dx;
            x += dx;
        }
        y += dy;
        if (grid[int(y) / ts][int(x) / ts] == 1)
        {
            dy = -dy;
            y += dy;
        }
    }
};

struct Player
{
    int x, y;
    int dx, dy;
    int previous_x, previous_y;
    int score;
    int moves;
    int threshold;
    int ocurences;
    int powerupsCount;
    int powerupScoreTarget;
    Sound sound;
};

void drop(int y, int x)
{
    if (grid[y][x] == 0)
        grid[y][x] = -1;
    if (grid[y - 1][x] == 0)
        drop(y - 1, x);
    if (grid[y + 1][x] == 0)
        drop(y + 1, x);
    if (grid[y][x - 1] == 0)
        drop(y, x - 1);
    if (grid[y][x + 1] == 0)
        drop(y, x + 1);
}

void centerTextInButton(Text &text, const RectangleShape &button)
{
    FloatRect bounds = text.getLocalBounds();

    text.setOrigin(
        bounds.left + bounds.width / 2.0f,
        bounds.top + bounds.height / 2.0f);

    Vector2f buttonCenter = button.getPosition() + button.getSize() / 2.0f;

    float verticalAdjust = text.getCharacterSize() * 0.1f;

    text.setPosition(buttonCenter.x, buttonCenter.y - verticalAdjust);
}

void centerRectangleInBackground(RectangleShape &rect, const Sprite &background)
{
    FloatRect rectBounds = rect.getLocalBounds();
    rect.setOrigin(rectBounds.left + rectBounds.width / 2.0f,
                   rectBounds.top + rectBounds.height / 2.0f);
    FloatRect bgBounds = background.getGlobalBounds();
    rect.setPosition(bgBounds.left + bgBounds.width / 2.0f,
                     bgBounds.top + bgBounds.height / 2.0f);
}

void Display_Start_1_2_Player_button(RenderWindow &window, Sprite &BackGround, Font &font, bool &Second_player_included)
{
    RectangleShape Start_button(Vector2f(200, 60));
    centerRectangleInBackground(Start_button, BackGround);
    Start_button.setFillColor(Color::Blue);

    RectangleShape Player1_button(Vector2f(200, 60));
    RectangleShape Player2_button(Vector2f(200, 60));

    float centerX = BackGround.getGlobalBounds().left + BackGround.getGlobalBounds().width / 2.0f;
    float centerY = BackGround.getGlobalBounds().top + BackGround.getGlobalBounds().height / 2.0f;

    Player1_button.setPosition(centerX - 100, centerY - 60 - 30);
    Player2_button.setPosition(centerX - 100, centerY + 60 + 30);

    Player1_button.setFillColor(Color::Blue);
    Player2_button.setFillColor(Color::Blue);

    Text buttonText("", font, 30);
    buttonText.setFillColor(Color::White);
    buttonText.setStyle(Text::Bold);

    int Start_1_Player_2_Difficulty_3 = 1;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }

        window.clear();
        window.draw(BackGround);

        if (Start_1_Player_2_Difficulty_3 == 1)
        {
            window.draw(Start_button);
            buttonText.setString("Start");
            buttonText.setPosition(centerX - 30, centerY - 20);
            window.draw(buttonText);

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
            {
                Vector2f mousePos(Mouse::getPosition(window));
                if (Start_button.getGlobalBounds().contains(mousePos))
                    Start_1_Player_2_Difficulty_3 = 2;
            }
        }
        else if (Start_1_Player_2_Difficulty_3 == 2)
        {
            window.draw(Player1_button);
            buttonText.setString("Player 1");
            centerTextInButton(buttonText, Player1_button);
            window.draw(buttonText);

            window.draw(Player2_button);
            buttonText.setString("Player 2");
            centerTextInButton(buttonText, Player2_button);
            window.draw(buttonText);

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
            {
                Vector2f mousePos(Mouse::getPosition(window));
                if (Player1_button.getGlobalBounds().contains(mousePos))
                {
                    Second_player_included = false;
                    return;
                }
                else if (Player2_button.getGlobalBounds().contains(mousePos))
                {
                    Second_player_included = true;
                    return;
                }
            }
        }

        window.display();
    }
}

void Display_4_level_Buttons(RenderWindow &window, Sprite &BackGround, Font &font, int &level)
{
    RectangleShape Easy_button(Vector2f(200, 60));
    RectangleShape Medium_button(Vector2f(200, 60));
    RectangleShape Hard_button(Vector2f(200, 60));
    RectangleShape Continue_button(Vector2f(200, 60));

    float centerX = window.getSize().x / 2.0f;
    float centerY = window.getSize().y / 2.0f;

    Easy_button.setPosition(centerX - 100, centerY - 180);
    Medium_button.setPosition(centerX - 100, centerY - 80);
    Hard_button.setPosition(centerX - 100, centerY + 20);
    Continue_button.setPosition(centerX - 100, centerY + 120);

    Easy_button.setFillColor(Color::Blue);
    Medium_button.setFillColor(Color::Blue);
    Hard_button.setFillColor(Color::Blue);
    Continue_button.setFillColor(Color::Blue);

    Text buttonText("", font, 25);
    buttonText.setFillColor(Color::White);
    buttonText.setStyle(Text::Bold);

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
            {
                Vector2f mousePos(Mouse::getPosition(window));

                if (Easy_button.getGlobalBounds().contains(mousePos))
                {
                    level = 1;
                    return;
                }
                else if (Medium_button.getGlobalBounds().contains(mousePos))
                {
                    level = 2;
                    return;
                }
                else if (Hard_button.getGlobalBounds().contains(mousePos))
                {
                    level = 3;
                    return;
                }
                else if (Continue_button.getGlobalBounds().contains(mousePos))
                {
                    level = 4;
                    return;
                }
            }
        }

        window.clear(Color::Black);

        window.draw(BackGround);

        window.draw(Easy_button);
        buttonText.setString("Easy");
        centerTextInButton(buttonText, Easy_button);
        window.draw(buttonText);

        window.draw(Medium_button);
        buttonText.setString("Medium");
        centerTextInButton(buttonText, Medium_button);
        window.draw(buttonText);

        window.draw(Hard_button);
        buttonText.setString("Hard");
        centerTextInButton(buttonText, Hard_button);
        window.draw(buttonText);

        window.draw(Continue_button);
        buttonText.setString("Continues");
        centerTextInButton(buttonText, Continue_button);
        window.draw(buttonText);

        window.display();
    }
}

void Display_Score_Exit_MainMenu_Button(RenderWindow &window, int score1, int score2, int time, Sprite &BackGround, Font &font, bool &replay_the_game)
{
    const float spacing = 20.f;
    const float buttonWidth = 200.f;
    const float buttonHeight = 60.f;
    const float outlineThickness = 2.f;

    RectangleShape exitButton, mainMenuButton;
    Text text;

    float centerX = window.getSize().x / 2.0f;
    float centerY = window.getSize().y / 2.0f;

    exitButton.setSize(Vector2f(200, 60));
    mainMenuButton.setSize(Vector2f(200, 60));

    exitButton.setFillColor(Color::Blue);
    mainMenuButton.setFillColor(Color::Blue);

    exitButton.setPosition(centerX - 100, centerY - 40);
    mainMenuButton.setPosition(centerX - 100, centerY + 50);

    text.setFont(font);
    text.setStyle(Text::Bold);

    while (window.isOpen())
    {
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();

            if (e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left)
            {
                Vector2f mousePos(e.mouseButton.x, e.mouseButton.y);

                if (exitButton.getGlobalBounds().contains(mousePos))
                {
                    window.close();
                }

                if (mainMenuButton.getGlobalBounds().contains(mousePos))
                {
                    replay_the_game = true;
                    return;
                }
            }
        }

        window.clear(Color::Black);
        window.draw(BackGround);

        text.setCharacterSize(40);
        string winnerMessage;
        if (score1 > score2)
            winnerMessage = "PLAYER 1 WINS!";
        else if (score2 > score1)
            winnerMessage = "PLAYER 2 WINS!";
        else
            winnerMessage = "IT'S A DRAW!";
        text.setString(winnerMessage);
        text.setFillColor(Color::Yellow);
        text.setPosition(N * ts / 2.0f - 200, Extra_Height / 2.0f);
        window.draw(text);

        text.setCharacterSize(30);
        text.setFillColor(Color::White);

        text.setString("Player 1: " + to_string(score1));
        text.setPosition(N * ts / 2.0f - 200, 60.f + Extra_Height / 2.0f);
        window.draw(text);

        text.setString("Player 2: " + to_string(score2));
        text.setPosition(N * ts / 2.0f - 200, 100.f + Extra_Height / 2.0f);
        window.draw(text);

        int minutes = time / 60;
        int seconds = time % 60;
        text.setCharacterSize(28);
        text.setString("Time Played: " + to_string(minutes) + " min " + to_string(seconds) + " sec");
        text.setPosition(N * ts / 2.0f - 200, 140.f + Extra_Height / 2.0f);
        window.draw(text);

        window.draw(exitButton);
        window.draw(mainMenuButton);

        text.setString("EXIT");
        centerTextInButton(text, exitButton);
        window.draw(text);

        text.setString("MAIN MENU");
        centerTextInButton(text, mainMenuButton);
        window.draw(text);

        window.display();
    }
}

void Save_Top5_PlayerScore_in_Top5_txt(int playerID, int newScore)
{
    struct Player_Point
    {
        string playerTag;
        int points;
    };

    Player_Point player_points[6];
    int count = 0;

    ifstream input("Top5.txt");
    if (input)
    {
        while (input >> player_points[count].playerTag >> player_points[count].points)
        {
            count++;
            if (count == 5)
                break;
        }
        input.close();
    }

    player_points[count].playerTag = "Player[" + to_string(playerID) + "]";
    player_points[count].points = newScore;
    count++;

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (player_points[j].points > player_points[i].points)
                swap(player_points[i], player_points[j]);
        }
    }

    if (count > 5)
        count = 5;

    ofstream output("Top5.txt");
    for (int i = 0; i < count; ++i)
        output << player_points[i].playerTag << " " << player_points[i].points << "\n";
}

int main()
{
    srand(time(0));

    RenderWindow window(VideoMode(N * ts, M * ts + Extra_Height + Extra_Height), "Xonix Game!");
    window.setFramerateLimit(60);

    Font font;
    font.loadFromFile("arial.ttf");

    Texture backgroundTexture;
    !backgroundTexture.loadFromFile("images/B.jpeg");

    Sprite background(backgroundTexture);
    background.setScale(
        float(window.getSize().x) / background.getTexture()->getSize().x,
        float(window.getSize().y) / background.getTexture()->getSize().y);

    bool Second_player_included = false;

    Texture t1, t2, t3;
    t1.loadFromFile("images/tiles.png");
    t2.loadFromFile("images/gameover.png");
    t3.loadFromFile("images/enemy.png");

    Music music;
    if (!music.openFromFile("Music.ogg"))
        return -1;
    music.setLoop(true);
    music.play();

    SoundBuffer SB;
    if (!SB.loadFromFile("Effect.wav"))
        return -1;

    Text text;
    text.setFont(font);
    text.setCharacterSize(25);
    text.setFillColor(Color::White);

    ////////

    Sprite sTile(t1), sGameover(t2), sEnemy(t3);
    sGameover.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);

    int Level_Type = 0;
    Player player1, player2;
    bool Game;
    float Timer_0_07_seconds = 0, Timer_20_seconds = 0;
    float powerUpUsing_Timer_3_seconds = 3;
    bool Enemy_stoped = false;
    Clock clock;

    Clock gameClock;
    int gameTime = 0;

    bool goback;

    do
    {
        Display_Start_1_2_Player_button(window, background, font, Second_player_included);

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
                grid[i][j] = 0;

        Display_4_level_Buttons(window, background, font, Level_Type);

        Enemy *a = nullptr;
        int enemyCount = Level_Type * 2;
        if (Level_Type == 4)
            enemyCount = 2;
        a = new Enemy[enemyCount];

        Game = true;
        goback = false;

        player1 = {N - 1, M - 1, 0, 0, N - 1, M - 1, 0, 0, 0, 0, 0, 50};
        player2 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 50};

        player1.sound.setBuffer(SB);
        player2.sound.setBuffer(SB);

        Timer_0_07_seconds = 0;
        Timer_20_seconds = 0;
        powerUpUsing_Timer_3_seconds = 3;
        Enemy_stoped = false;

        clock.restart();
        gameClock.restart();
        gameTime = 0;

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
                if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
                    grid[i][j] = 1;

        while (window.isOpen())
        {
            float time = clock.getElapsedTime().asSeconds();
            clock.restart();
            Timer_0_07_seconds += time;
            Timer_20_seconds += time;
            powerUpUsing_Timer_3_seconds += time;

            Event e;
            while (window.pollEvent(e))
            {
                if (e.type == Event::Closed)
                {
                    window.close();
                }

                if (e.type == Event::KeyPressed)
                    if (e.key.code == Keyboard::Escape)
                    {
                        window.close();
                        goback = false;
                        break;
                    }
            }

            if (!window.isOpen())
            {
                break;
            }

            window.clear();
            window.draw(background);

            gameTime = gameClock.getElapsedTime().asSeconds();

            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                player1.dx = -1;
                player1.dy = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                player1.dx = 1;
                player1.dy = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::Up))
            {
                player1.dx = 0;
                player1.dy = -1;
            }
            if (Keyboard::isKeyPressed(Keyboard::Down))
            {
                player1.dx = 0;
                player1.dy = 1;
            }
            if (Keyboard::isKeyPressed(Keyboard::RShift))
            {
                if (player1.powerupsCount > 0 && powerUpUsing_Timer_3_seconds >= 3.f)
                {

                    powerUpUsing_Timer_3_seconds = 0;
                    player1.powerupsCount--;
                }
            }

            if (Timer_20_seconds >= 20.f)
            {
                if (Level_Type == 4)
                {
                    Enemy *temp = new Enemy[enemyCount + 1];
                    for (int i = 0; i < enemyCount; i++)
                        temp[i] = a[i];
                    delete[] a;
                    a = temp;
                    enemyCount++;
                }

                const float speedFactor = 1.2f;

                for (int i = 0; i < enemyCount; i++)
                {
                    a[i].dx *= speedFactor;
                    a[i].dy *= speedFactor;
                }
                Timer_20_seconds = 0;
            }

            if (Timer_0_07_seconds > 0.07)
            {
            
                player1.previous_x = player1.x;
                player1.previous_y = player1.y;
                player1.x += player1.dx;
                player1.y += player1.dy;

                if (player1.x < 0)
                    player1.x = 0;
                if (player1.x > N - 1)
                    player1.x = N - 1;
                if (player1.y < 0)
                    player1.y = 0;
                if (player1.y > M - 1)
                    player1.y = M - 1;

                if (grid[player1.y][player1.x] == 2)
                    Game = false;
                if (grid[player1.y][player1.x] == 0)
                {
                    grid[player1.y][player1.x] = 2;
                    // player1.score++;
                    player1.moves++;
                }
            }

            if (grid[player1.y][player1.x] == 1)
            {
                player1.dx = player1.dy = 0;
                int count = 0;

                if (grid[player1.previous_y][player1.previous_x] == 2)
                {
                    for (int i = 0; i < enemyCount; i++)
                        drop(a[i].y / ts, a[i].x / ts);

                    for (int i = 0; i < M; i++)
                        for (int j = 0; j < N; j++)
                            if (grid[i][j] == -1)
                                grid[i][j] = 0;
                            else if (grid[i][j] == 0 || grid[i][j] == 2)
                            {
                                grid[i][j] = 1;
                                count++;

                                player1.score++;
                                if (player1.score > player1.powerupScoreTarget)
                                {
                                    player1.powerupsCount++;

                                    if (player1.powerupScoreTarget == 50)
                                        player1.powerupScoreTarget = 70;
                                    else
                                        player1.powerupScoreTarget += 30;
                                }
                            }

                    if (count >= player1.threshold)
                    {
                        if (player1.ocurences > 5)
                        {
                            player1.score += 3 * count;
                        }
                        else if (player1.ocurences > 3)
                        {
                            player1.score += count;
                            player1.threshold = 5;
                        }

                        player1.ocurences++;
                    }

                    if (count > 1)
                        player1.sound.play();
                }
            }

            if (Second_player_included == true)
            {

                if (Keyboard::isKeyPressed(Keyboard::A))
                {
                    player2.dx = -1;
                    player2.dy = 0;
                }
                if (Keyboard::isKeyPressed(Keyboard::D))
                {
                    player2.dx = 1;
                    player2.dy = 0;
                }
                if (Keyboard::isKeyPressed(Keyboard::W))
                {
                    player2.dx = 0;
                    player2.dy = -1;
                }
                if (Keyboard::isKeyPressed(Keyboard::S))
                {
                    player2.dx = 0;
                    player2.dy = 1;
                }
                if (Keyboard::isKeyPressed(Keyboard::Space))
                {
                    if (player2.powerupsCount > 0 && powerUpUsing_Timer_3_seconds >= 3.f)
                    {

                        powerUpUsing_Timer_3_seconds = 0;
                        player2.powerupsCount--;
                    }
                }

                if (Timer_0_07_seconds > 0.07)
                {
                    player2.previous_x = player2.x;
                    player2.previous_y = player2.y;

                    player2.x += player2.dx;
                    player2.y += player2.dy;

                    if (player2.x < 0)
                        player2.x = 0;
                    if (player2.x > N - 1)
                        player2.x = N - 1;
                    if (player2.y < 0)
                        player2.y = 0;
                    if (player2.y > M - 1)
                        player2.y = M - 1;

                    if (grid[player2.y][player2.x] == 3 || grid[player2.y][player2.x] == 2)
                        Game = false;
                    if (grid[player2.y][player2.x] == 0)
                    {
                        grid[player2.y][player2.x] = 3;
                        // player2.score++;
                        player2.moves++;
                    }
                }

                if (grid[player2.y][player2.x] == 1)
                {
                    player2.dx = player2.dy = 0;
                    int count = 0;

                    if (grid[player2.previous_y][player2.previous_x] == 3)
                    {

                        for (int i = 0; i < enemyCount; i++)
                            drop(a[i].y / ts, a[i].x / ts);
                        for (int i = 0; i < M; i++)
                            for (int j = 0; j < N; j++)
                                if (grid[i][j] == -1)
                                    grid[i][j] = 0;
                                else if (grid[i][j] == 0 || grid[i][j] == 3)
                                {
                                    grid[i][j] = 1;
                                    count++;

                                    player2.score++;
                                    if (player2.score > player2.powerupScoreTarget)
                                    {
                                        player2.powerupsCount++;

                                        if (player2.powerupScoreTarget == 50)
                                            player2.powerupScoreTarget = 70;
                                        else
                                            player2.powerupScoreTarget += 30;
                                    }
                                }

                        if (count >= player2.threshold)
                        {
                            if (player2.ocurences > 5)
                                player2.score += 3 * count;
                            else if (player2.ocurences > 3)
                            {
                                player2.score += count;
                                player2.threshold = 5;
                            }

                            player2.ocurences++;
                        }
                        if (count > 1)
                            player2.sound.play();
                    }
                }
            }

            if (Timer_0_07_seconds > 0.07)
                Timer_0_07_seconds = 0;

            if (powerUpUsing_Timer_3_seconds > 3.f)
            {
                for (int i = 0; i < enemyCount; i++)
                    a[i].move();
            }

            for (int i = 0; i < enemyCount; i++)
                if (grid[int(a[i].y) / ts][int(a[i].x) / ts] == 2 || grid[int(a[i].y) / ts][int(a[i].x) / ts] == 3)
                    Game = false;

            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                {
                    if (grid[i][j] == 0)
                        continue;
                    if (grid[i][j] == 1)
                        sTile.setTextureRect(IntRect(0, 0, ts, ts));
                    if (grid[i][j] == 2)
                        sTile.setTextureRect(IntRect(3 * ts, 0, ts, ts));
                    if (grid[i][j] == 3)
                        sTile.setTextureRect(IntRect(4 * ts, 0, ts, ts));
                    sTile.setPosition(j * ts, i * ts + Extra_Height);
                    window.draw(sTile);
                }

            sTile.setTextureRect(IntRect(2 * ts, 0, ts, ts));
            sTile.setPosition(player1.x * ts, player1.y * ts + Extra_Height);
            window.draw(sTile);

            if (Second_player_included == true)
            {
                sTile.setTextureRect(IntRect(6 * ts, 0, ts, ts));
                sTile.setPosition(player2.x * ts, player2.y * ts + Extra_Height);
                window.draw(sTile);
            }

            for (int i = 0; i < enemyCount; i++)
                if (grid[int(a[i].y) / ts][int(a[i].x) / ts] == 2 || grid[int(a[i].y) / ts][int(a[i].x) / ts] == 3)
                    Game = false;

            sEnemy.rotate(10);
            for (int i = 0; i < enemyCount; i++)
            {
                sEnemy.setPosition(a[i].x, a[i].y + Extra_Height);
                window.draw(sEnemy);
            }

            int minutes = gameTime / 60;
            int seconds = gameTime % 60;

            text.setString("Time: " + to_string(minutes) + " min " + to_string(seconds) + " sec");
            text.setPosition(N * ts / 2 + 20.f, 10.f);
            window.draw(text);

            text.setString("Player 1: " + to_string(player1.score));
            text.setPosition(20.f, 10.f);
            window.draw(text);

            text.setString("P1 Moves: " + to_string(player1.moves));
            text.setPosition(20.f, 40.f);
            window.draw(text);

            text.setString("Player 1 PowerUps: " + to_string(player1.powerupsCount) + " [RShift Key]");
            text.setPosition(20.f, 70.f);
            window.draw(text);

            if (Second_player_included == true)
            {
                text.setString("Player 2: " + to_string(player2.score));
                text.setPosition(20.f, M * ts + Extra_Height + 10.f);
                window.draw(text);

                text.setString("P2 Moves: " + to_string(player2.moves));
                text.setPosition(20.f, M * ts + Extra_Height + 40.f);
                window.draw(text);

                text.setString("Player 2 PowerUps: " + to_string(player2.powerupsCount) + " [Space Key]");
                text.setPosition(20.f, M * ts + Extra_Height + 70.f);
                window.draw(text);
            }

            if (!Game)
                break;

            window.display();
        }

        Save_Top5_PlayerScore_in_Top5_txt(1, player1.score);

        if (Second_player_included == true)
            Save_Top5_PlayerScore_in_Top5_txt(2, player2.score);

        Display_Score_Exit_MainMenu_Button(window, player1.score, player2.score, gameTime, background, font, goback);

        delete[] a;

    } while (goback && window.isOpen());

    return 0;
}
