#include <SFML/Graphics.hpp>
#include <random>
#include <iostream>

// FIRST GAME MADE USING SFML.
// KEEP THE BALL ALIVE.

int main () {

    unsigned int width =  640;
    unsigned int height = 640;

    sf :: RenderWindow *window = new sf :: RenderWindow (

                                                         sf :: VideoMode({width, height}),
                                                         "BOUNCE"

                                                         );
    sf :: RectangleShape board ({200, 10});
    board.setOrigin(board.getGeometricCenter());
    board.setPosition({width/2.0f, 625});

    sf :: RectangleShape ball ({20.0f, 20.0f});
    ball.setFillColor(sf :: Color :: Red);
    ball.setOrigin(ball.getGeometricCenter());
    ball.setPosition({320.0f, 0.0f});


    sf::Font font;
    if (!font.openFromFile("C:/Users/nisha/Downloads/mono-mmm-5/monoMMM_5.ttf")) {
        return -1;
    }

    sf::Text text(font, "GOOD LUCK!", 30);
    text.setFillColor(sf::Color::White);
    text.setScale({0.6f, 0.6f});
    text.setPosition({width/2.0f + 90, 590.0f});

    bool board_collision = false;
    float y = 0.4f, x = 0.0f;

    bool lost_game = false;
    bool kill_enemy = false;

    std::random_device rd;
    std::mt19937 gen(rd());

    std :: uniform_real_distribution <float> dist(-0.4f, 0.0f);
    std :: uniform_real_distribution <float> dist2 (0.0f, 0.4f);
    std :: uniform_real_distribution <float> size1 (5.0f, 200.0f);

    float board_speed = 0.2f;

    int points = 0;

    while (window -> isOpen()) {
        while (const std :: optional event = window -> pollEvent ()) {
            if (event -> is < sf :: Event :: Closed > ()) {
                window -> close();}


            else if (const auto *keyPressed = event -> getIf < sf :: Event :: KeyPressed > ()) {
                if (keyPressed -> scancode == sf :: Keyboard :: Scancode :: Escape) {
                    window -> close(); }}}

        if (sf :: Keyboard :: isKeyPressed (sf :: Keyboard :: Scan :: D)) {
                board.move({board_speed, 0.0f});
                text.move({board_speed, 0.0f});
        }

        else if (sf :: Keyboard :: isKeyPressed (sf :: Keyboard :: Scan :: A)) { board.move({(-1*board_speed), 0.0f}); text.move({-1*board_speed, 0.0f});}

        if (board.getGlobalBounds().findIntersection(ball.getGlobalBounds()) && board_collision == false) {

            ball.setFillColor(sf :: Color :: Red);

            board_collision = true;

            y = -0.4f;

            float random = dist(gen);
            float random2 = dist(gen);

            x = random; y = random2;

            points ++;

            float random5 = size1 (gen);

            // ball.setSize({random5, random5});

            ball.setOrigin(ball.getGeometricCenter());

            std :: cout << "hit!";

        }

        sf::Vector2f pos2 = board.getPosition();

        if (pos2.x >= 680) { board.setPosition({50.0f, 625.0f}); text.setPosition({50.0f + 90.0f, 590.0f}); }

        else if (pos2.x <= 20) { board.setPosition({590.0f, 625.0f}); text.setPosition({590.0f + 90.0f, 590.0f});}

        sf::Vector2f pos = ball.getPosition();

        if (pos.y <= 10.0f) { float random4 = dist2(gen); y = random4; board_collision = false; }

        if (pos.x <= 0) { float random3 = dist2(gen); x = random3;board_collision = false; }

        if (pos.x >= 640) { float random4 = dist(gen); x = random4;board_collision = false; }

        if (pos.y >= 640) {

            lost_game = true;

            std :: cout << "\n=======================================================" << std :: endl;
            std :: cout << "\nYOU LOSE! :( \nPOINTS -> " << points << std :: endl;
            std :: cout << "\n=======================================================\n" << std :: endl; break;

        }

        ball.move({x, y});

        std::string s = std::to_string(points);

        text.setString(s);

        if (lost_game == false) {
            window -> clear();
            window -> draw (text);
            window -> draw (board);
            window -> draw (ball);
            window -> display();

        }

    }

    delete window;
    return 0;
}
