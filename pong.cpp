
#include <iostream>
#include <SFML/Graphics.hpp>
#include <random>
#include <vector>

enum directions {down, right, up, left};

int main () {

    unsigned int width =  640;
    unsigned int height = 640;

    sf :: RenderWindow *window = new sf :: RenderWindow (

                                                         sf :: VideoMode({width, height}),
                                                         "TITLE");

    sf :: Texture texture;

    if (!texture.loadFromFile("C:/Users/nisha/OneDrive/Desktop/SFML_experiment/Sprite.png")) {
        std :: cerr << "ERROR : COULD NOT LOAD FILE" << std :: endl;
        return -1;
    }

    sf :: Sprite sprite (texture);
    sf :: IntRect dir[4];

    for (int i = 0; i < 4; ++i) {
        dir[i] = sf :: IntRect({320 * i, 0}, {320, 320});
    }

    sprite.setTextureRect(dir[down]);
    sprite.setOrigin({160,160});
    sprite.setPosition({width/2.0f, height/2.0f});

    sf :: CircleShape circle (30.0f);
    circle.setFillColor(sf :: Color :: Red);
    circle.setOutlineThickness(15.0f);
    circle.setOutlineColor(sf :: Color :: White);
    circle.setOrigin(circle.getGeometricCenter());
    circle.setPosition({width/2.0f, height/2.0f});

    float x = 0.02f, y = 0.02f;

    bool color_yellow = false;

    while (window -> isOpen()) {
        while (const std :: optional event = window -> pollEvent ()) {
            if (event -> is < sf :: Event :: Closed > ()) {
                window -> close();}
            else if (const auto *keyPressed = event -> getIf < sf :: Event :: KeyPressed > ()) {
                if (keyPressed -> scancode == sf :: Keyboard :: Scancode :: Escape) {
                    window -> close(); }}}

        if (sf :: Keyboard :: isKeyPressed (sf :: Keyboard :: Scan :: S)) {
            sprite.move({0.0f, 0.3f});
            sprite.setTextureRect(dir[down]);

        }

        else if (sf :: Keyboard :: isKeyPressed (sf :: Keyboard :: Scan :: W)) {
            sprite.move({0.0f, -0.3f}); sprite.setTextureRect(dir[up]);
        }

        else if (sf :: Keyboard :: isKeyPressed (sf :: Keyboard :: Scan :: D)) {
            sprite.move({0.3f, 0.0f}); sprite.setTextureRect(dir[right]);
        }

        else if (sf :: Keyboard :: isKeyPressed (sf :: Keyboard :: Scan :: A)) {
            sprite.move({-0.3f, 0.0f}); sprite.setTextureRect(dir[left]);
        }


        sf::Vector2f pos = circle.getPosition();
        sf::Vector2f pos2 = sprite.getPosition();

        if (pos.x >= 590.0f || pos.y >= 590.0f) {
            x = -0.2f; y = -0.2f;
        }

        else if (pos.x <= 45.0f || pos.y <= 45.0f) {
            x = 0.2f; y = 0.2f;
        }

        if ((pos2.x >= pos.x ) && (pos2.x <= pos.x + 120) && (pos2.x-150 >= pos.x - 120)){

            color_yellow = true;

        }

        else {


            color_yellow = false;
        }

        if (color_yellow == true) {

            circle.setFillColor(sf :: Color :: Yellow);

        }

        else {

            circle.setFillColor(sf :: Color :: Red);

        }

        window -> clear();

        window -> draw (circle);

        window -> draw(sprite);

        window -> display();

    }


    delete window;
    return 0;

}
