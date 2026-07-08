#include <SFML/Graphics.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Audio.hpp>
#include<iostream>
#include<string>
#include<fstream>
#include<vector>
using namespace std;
using namespace sf;

struct MOUSE
{

    bool outstart = true;
    bool outaudio = true;
    bool outquit1 = true;
    bool outcontinue = true;
    bool outrestart = true;
    bool outquit2 = true;

    bool on_first_button = false;
    bool on_second_button = false;
    bool on_third_button = false;

};
struct SCORE {
    int tentho;
    int tho;
    int hun;
    int tens;
    int ones;


}Score;

Sprite menu_view; Texture menutex;            //menu1
Sprite start_button_view; Texture menustex;
Sprite audio_button_view; Texture menuatex;  Sprite audio; Texture audiotex;
Sprite menu_quit1_view; Texture menuqtex;

Sprite menu2_view; Texture menu2tex;          //menu2
Sprite menu_continue_view; Texture menuctex;
Sprite menu_restart_view; Texture menurtex;
Sprite menu_quit2_view; Texture menuq2tex;

Sprite bg[3], ground[2]; Texture bg0tex, cloud1tex, cloud2tex, ground1;  //background

Sprite dino;  Texture dinotex;                 //dino

Sprite enemy[8]; Texture enemyShape;           //enemy

Sprite restartsp; Texture restartimg;         //restart img

Font font;                              //FONT

Text gameovertext("GAME OVER!!", font); //gameover text

Text scoreText[6];                      //score text
Text highscoreText[6];
Text HI(" ", font, 20);

Sound score_sound; SoundBuffer sound_buffer; //score sound
Sound menusound; SoundBuffer menusoundbuff;    //menu sound
Sound jumpsound, collision; SoundBuffer jump, die; //jump,collision sound
Sound checking_sound; SoundBuffer checking_soundbuff;

void loadfromfile();
void setTexture();
void setPosition();
void setScale();
void setTextureRect(int& tree_rect);
void text();
void set_color();

void checking_mouse_position(Vector2i mousepos1, MOUSE& mouse);

void dino_animation(bool& jumping, int& number_of_same_rect, Sprite& dino);   //dino
void dino_jumping(bool& jumping, float& jumpVelocity, float& gravity, Sprite& dino);
void dino_down(int& number_of_same_rect_down, bool jumping, Sprite& dino);


void set_pos_of_enemy(Sprite enemy[], int frametime, int& bird_rect, int& time_to_show_enemy, int treespeed);   //enemy
void view_of_the_bird(Sprite enemy[], int& bird_rect, int frametime);

void ckeck_if_out_screen(Sprite array[], int i);          //background

void gameoverfn(int& menu_option, bool& gameover);  //game over
void if_restart_clicked(int& menu_option, bool& gameover, Vector2i mousepos);

int temporary_score;                                                       //score
void High_score_initialization(int& score, Text highscoreText[], int& high_score);
void put_score_in_file(int& score);
void put_file_in_highscore_Text(Text highscoreText[], int& high_score);
void update_highscore(int score, int high_score);

void update_score(int& score, SCORE& Score, int& high_score, Sound& score_sound, int& scoreindex);
void score_incrmnt_and_view(int& scoreindex, int& score, int temporary_score);
void intscore_to_textscore(SCORE& Score, Text scoreText[]);
//volume editing
void checking_if_volume_out_of_range(Sound checking_sound, bool& volume_over_range, bool& volume_under_range);
void volume_decrease(bool& volume_under_range);
void volume_increase(bool& volume_over_range);
void change_volume_by_keyboard(bool& volume_under_range, bool& volume_over_range, int& menu_option);
void change_volume_by_mouse(Vector2i mousepos, bool& volume_under_range, bool& volume_over_range, int& menu_option);

int main()
{

    MOUSE mouse;
    RenderWindow window(VideoMode(1200, 400), "google dinosour");
    window.setFramerateLimit(30);


    int menu_option = 0;


    int color_degree = 255, time_counter = 0; bool iswhite = true;//from black to white and the opposite

    bool message = false; //sending message if it was black and will turn to white


    bool volume_over_range = false; //volume editing
    bool volume_under_range = false;


    bool jumping = false;         //dino jumping
    float jumpVelocity = 0;
    float gravity = 2.2;
    int dino_rect = 0;           //dino texture rect
    int number_of_same_rect = 0; //making dino texture slower
    int number_of_same_rect_down = 0;


    int frametime = 0;   //for enemy
    int tree_rect = 0;
    int treespeed = 1;
    int bird_rect = 0;
    int time_to_show_enemy = 50;

    bool gameover = false;  //game over

    loadfromfile();
    setTexture();
    setPosition();
    setScale();
    setTextureRect(tree_rect);
    text();
    set_color();

    //score
    int scoreindex = 0; //control speed
    int score = 0;
    int high_score;
    High_score_initialization(score, highscoreText, high_score);


    while (window.isOpen()) {

        srand(static_cast<unsigned>(time(NULL)));//for random


        Event event;
        while (window.pollEvent(event)) {

            if (event.type == Event::Closed) {
                window.close();
                update_highscore(score, high_score);
            }

        }


        if (menu_option == 0) {

            window.clear(Color(255, 255, 255));
            window.draw(bg[0]);

            Vector2i mousepos1 = Mouse::getPosition(window);

            //button view----------------------------------------------------------

            checking_mouse_position(mousepos1, mouse);
            if (mouse.on_first_button) {
                //start
                window.draw(start_button_view);

                mouse.outaudio = true; //for the sound
                mouse.outquit1 = true;
            }
            else if (mouse.on_second_button) {
                //audio
                window.draw(audio_button_view);

                mouse.outstart = true; //for the sound
                mouse.outquit1 = true;
            }
            else if (mouse.on_third_button) {
                //quit
                window.draw(menu_quit1_view);

                mouse.outstart = true; //for the sound
                mouse.outaudio = true;
            }
            else {
                window.draw(menu_view);

                mouse.outstart = true; //for the sound
                mouse.outaudio = true;
                mouse.outquit1 = true;
            }

            //button sound----------------------------------------------------------

            if (mouse.on_first_button && menusound.getStatus() == menusound.Stopped && mouse.outstart == true) {
                //start sound
                menusound.play();
                mouse.outstart = false;

            }
            else if (mouse.on_second_button && menusound.getStatus() == menusound.Stopped && mouse.outaudio == true) {
                //audio sound
                menusound.play();
                mouse.outaudio = false;

            }
            else if (mouse.on_third_button && menusound.getStatus() == menusound.Stopped && mouse.outquit1 == true) {
                //quit sound
                menusound.play();
                mouse.outquit1 = false;

            }


            //button click switch-------------------------------------------------

            if (Mouse::isButtonPressed(Mouse::Left)) {


                Vector2i mousepos = Mouse::getPosition(window);
                checking_mouse_position(mousepos, mouse);
                if (mouse.on_first_button)
                    //start
                    menu_option = 1;

                if (mouse.on_second_button)
                    //audio
                    menu_option = 6;

                if (mouse.on_third_button)
                    //quit
                    menu_option = 2;


            }




        }
        else if (menu_option == 1) {
            

            time_counter = time_counter++;
            if (iswhite) {
                //switching to white
                if (color_degree <= 245 ) {
                    color_degree = color_degree + 10;
                }

                window.clear(Color(color_degree, color_degree, color_degree));

                if (time_counter == 200) { //will go to black every 200
                    time_counter = 0;
                    iswhite = false;
                }
            }
            if (iswhite == false) {
                //switching to black
                if (color_degree >= 10) {
                    color_degree = color_degree - 10;
                }
                window.clear(Color(color_degree, color_degree, color_degree));
                if (time_counter == 200) { //will turn to white every 200
                    iswhite = true;
                    time_counter = 0;
                    
                }
            }

            /*dino animation first try
            x = 2 + (x % 2);
            dino.setTextureRect(IntRect(88 * x, 0, 88, 95));
            x++;*/

            //dino

            dino_animation(jumping, number_of_same_rect, dino);
            dino_jumping(jumping, jumpVelocity, gravity, dino);
            dino_down(number_of_same_rect_down, jumping, dino);

            //score
            for (int i = 1; i < 6; i++) {
                window.draw(highscoreText[i]);
                window.draw(scoreText[i]);
            }
            window.draw(HI);

            update_score(score, Score, high_score, score_sound, scoreindex);
            intscore_to_textscore(Score, scoreText);

            //background 

            // first the background with no clouds starts moving one time
            bg[0].move(-7 - treespeed, 0);
            window.draw(bg[0]);
            //clouds
            for (int i = 1; i < 3; i++) {
                ckeck_if_out_screen(bg, i);
                bg[i].move(-7, 0);
                window.draw(bg[i]);
            }
            //ground
            for (int j = 0; j < 2; j++) {
                ckeck_if_out_screen(ground, j);
                ground[j].move(-7 - treespeed, 0);
                window.draw(ground[j]);

            }

            //random enemy

            //control speed & draw
            if (frametime % 200 == 0) {

                treespeed= treespeed+2;
                for (int i = 0; i < 8; i++) {

                    if (i == 7 && frametime < 300)
                        break;

                    window.draw(enemy[i]);
                }

                if (treespeed >= 10) {
                    //treespeed = 9;
                    treespeed++;
                    if (treespeed >= 16)
                        treespeed = 15;
                    gravity = 2.7; //when speed is getting faster..make dino jump faster

                }

            }
            else {
                for (int i = 0; i < 8; i++) {
                    if (i == 7 && frametime < 300)
                        break;

                    enemy[i].move(-7 - treespeed, 0);
                    window.draw(enemy[i]);

                }
            }
            set_pos_of_enemy(enemy, frametime, bird_rect, time_to_show_enemy, treespeed);
            view_of_the_bird(enemy, bird_rect, frametime);
            frametime++;


            //game over

            gameoverfn(menu_option, gameover);


            //show pause menu that mean menu_option 3
            if (Keyboard::isKeyPressed(Keyboard::Escape)) {
                menu_option = 3;
            }

        }
        else if (menu_option == 2) {
            //quit
            window.close();
            update_highscore(score, high_score);
        }
        else if (menu_option == 3) {
            //pause menu

            window.clear(Color(color_degree, color_degree, color_degree));

            for (int i = 0; i < 3; i++) {
                window.draw(bg[i]);
            }
            for (int j = 0; j < 2; j++) {
                window.draw(ground[j]);
            }
            for (int i = 0; i < 8; i++) {
                window.draw(enemy[i]);
            }

            Vector2i mousepos2 = Mouse::getPosition(window);
            checking_mouse_position(mousepos2, mouse);
            //where the mouse standes --> will change the view of the menu

            if (mouse.on_first_button) {
                //continue
                window.draw(menu_continue_view);

                mouse.outrestart = true;
                mouse.outquit2 = true;
            }
            else if (mouse.on_second_button) {
                //restart
                window.draw(menu_restart_view);

                mouse.outcontinue = true;
                mouse.outquit2 = true;
            }
            else if (mouse.on_third_button) {
                //quit2
                window.draw(menu_quit2_view);

                mouse.outcontinue = true;
                mouse.outrestart = true;


            }
            else {
                window.draw(menu2_view);

                mouse.outcontinue = true;
                mouse.outrestart = true;
                mouse.outquit2 = true;
            }


            //where the mouse standes --> will make a sound

            if (mouse.on_first_button && menusound.getStatus() == menusound.Stopped && mouse.outcontinue == true) {

                menusound.play();
                mouse.outcontinue = false;

            }
            else if (mouse.on_second_button && menusound.getStatus() == menusound.Stopped && mouse.outrestart == true) {

                menusound.play();
                mouse.outrestart = false;

            }
            else if (mouse.on_third_button && menusound.getStatus() == menusound.Stopped && mouse.outquit2 == true) {

                menusound.play();
                mouse.outquit2 = false;

            }

            //what the mouse clicks

            if (Mouse::isButtonPressed(Mouse::Left)) {


                Vector2i mousepos = Mouse::getPosition(window);
                checking_mouse_position(mousepos, mouse);

                if (mouse.on_first_button)
                    //continue
                    menu_option = 1;

                if (mouse.on_second_button)
                    //restart
                    menu_option = 5;

                if (mouse.on_third_button)
                    //quit
                    menu_option = 2;


            }


        }
        else if (menu_option == 5) {
            //resturt

            //dino 
            gravity = 2.2;
            dino.setPosition(0, (290));
            dino.setTextureRect(IntRect(88 * 2, 0, 88, 95));
            //enemy pos editing
            for (int i = 0; i < 8; i++) {
                enemy[i].setPosition(100000, -133);
            }
            //background position editing
            bg[0].setPosition(0, 0);
            bg[1].setPosition(1200, 0);
            bg[2].setPosition(2400, 0);

            ground[0].setPosition(1200, 0);
            ground[1].setPosition(2400, 0);


            //switching color
            color_degree = 255, time_counter = 0; iswhite = true;

            frametime = 0;            //for enemy
            treespeed = 1;
            tree_rect = 0;
            bird_rect = 0;
            time_to_show_enemy = 50;

            score = 0;  //score

            iswhite = true;

            menu_option = 1;

        }
        else if (menu_option == 6) {
            //audio
            window.clear(Color(255, 255, 255));
            window.draw(bg[0]);
            window.draw(audio);


            checking_if_volume_out_of_range(checking_sound, volume_over_range, volume_under_range);
            change_volume_by_keyboard(volume_under_range, volume_over_range, menu_option);

            // change volume by mouse
            if (Mouse::isButtonPressed(Mouse::Left)) {
                Vector2i mousepos = Mouse::getPosition(window);
                change_volume_by_mouse(mousepos, volume_under_range, volume_over_range, menu_option);
            }



        }



        if (gameover) {
            //draw all
            window.clear(Color(color_degree, color_degree, color_degree));

            for (int i = 0; i < 3; i++) {
                window.draw(bg[i]);
            }
            for (int j = 0; j < 2; j++) {
                window.draw(ground[j]);
            }
            for (int i = 0; i < 8; i++) {
                window.draw(enemy[i]);
            }

            RectangleShape screen(Vector2f(1200, 750));
            screen.setFillColor(Color(0, 0, 0, 130));

            window.draw(screen);
            window.draw(gameovertext);
            window.draw(restartsp);

            Vector2i mousepos3 = Mouse::getPosition(window);
            if_restart_clicked(menu_option, gameover, mousepos3);
            update_highscore(score, high_score);
        }

        window.draw(dino);
        window.display();

    }



    return 0;
}

void loadfromfile() {
    //sprites
    menutex.loadFromFile("menu finall.png");     //first menu 
    menustex.loadFromFile("start menu.png");
    menuatex.loadFromFile("audio menu.png");
    menuqtex.loadFromFile("quit menu1.png");

    menu2tex.loadFromFile("menu2.png");          //second menu
    menuctex.loadFromFile("continue menu.png");
    menurtex.loadFromFile("restart menu.png");
    menuq2tex.loadFromFile("quit menu2.png");
    audiotex.loadFromFile("audio1.png");

    bg0tex.loadFromFile("bg0.png");         //background  
    cloud1tex.loadFromFile("clouds1.png");
    cloud2tex.loadFromFile("clouds2.png");

    ground1.loadFromFile("ground1.png");

    dinotex.loadFromFile("dinofinal.png");         //dino

    enemyShape.loadFromFile("enemy final.png");    //enemy

    restartimg.loadFromFile("restart-.png");      //restart img

    font.loadFromFile("PressStart2P-Regular.ttf"); //font

    //sound
    checking_soundbuff.loadFromFile("quietschendes-fx-111503.ogg");
    menusoundbuff.loadFromFile("click.ogg"); //menu
    sound_buffer.loadFromFile("point.wav");  //score
    die.loadFromFile("die.wav");             //collision
    jump.loadFromFile("jump.wav");           //jump
}
void setTexture() {
    //sprites
    menu_view.setTexture(menutex);            //first menu 
    start_button_view.setTexture(menustex);
    audio_button_view.setTexture(menuatex);
    menu_quit1_view.setTexture(menuqtex);

    menu2_view.setTexture(menu2tex);          //second menu
    menu_continue_view.setTexture(menuctex);
    menu_restart_view.setTexture(menurtex);
    menu_quit2_view.setTexture(menuq2tex);
    audio.setTexture(audiotex);

    bg[0].setTexture(bg0tex);                 //background
    bg[1].setTexture(cloud1tex);
    bg[2].setTexture(cloud2tex);

    ground[0].setTexture(ground1);
    ground[1].setTexture(ground1);

    dino.setTexture(dinotex);                 //dino

    //enemy
    for (int i = 0; i < 8; i++) {
        enemy[i].setTexture(enemyShape);
    }

    restartsp.setTexture(restartimg);       //restart img

    //sound
    checking_sound.setBuffer(checking_soundbuff);
    menusound.setBuffer(menusoundbuff);  //menu
    score_sound.setBuffer(sound_buffer);       //score
    jumpsound.setBuffer(jump);           //jump
    collision.setBuffer(die);            //collision

}
void setPosition() {

    menu_view.setPosition(250, -50);                 //first menu 
    start_button_view.setPosition(250, -50);
    audio_button_view.setPosition(250, -50);
    menu_quit1_view.setPosition(250, -50);

    menu2_view.setPosition(250, -50);                //second menu
    menu_continue_view.setPosition(250, -50);
    menu_restart_view.setPosition(250, -50);
    menu_quit2_view.setPosition(250, -50);
    audio.setPosition(250, -50);

    bg[1].setPosition(1200, 0);                      //background
    bg[2].setPosition(2400, 0);

    ground[0].setPosition(1200, 0);
    ground[1].setPosition(2400, 0);

    dino.setPosition(0, (290));                      //dino

    //enemy
    for (int i = 0; i < 8; i++) {
        enemy[i].setPosition(100000, -133);
    }

    restartsp.setPosition(545, 200);             //restart img


}
void setScale() {

    bg[0].setScale(2, 2);     //background
    bg[1].setScale(2, 2);
    bg[2].setScale(2, 2);

    ground[0].setScale(2.1, 2);
    ground[1].setScale(2.1, 2);

    dino.scale(1, 1);     //dino
    //enemy
    for (int i = 0; i < 7; i++) {
        enemy[i].setScale(Vector2f(0.7, 0.7));
    }

    restartsp.setScale(1.6, 1.6);     //restart img
}
void setTextureRect(int& tree_rect) {

    dino.setTextureRect(IntRect(0, 0, 88, 95));  //dino

    //trees
    for (int i = 0; i < 8; i++) {
        if (i < 3) {
            enemy[i].setTextureRect(IntRect(tree_rect * 41, 132, 41, 93));
            enemy[i + 3].setTextureRect(IntRect(tree_rect * 63, 0, 63, 132));
        }
        tree_rect++;
        tree_rect %= 3;
        enemy[6].setTextureRect(IntRect(486, 96, 134, 132));//big tree
        enemy[7].setTextureRect(IntRect(0, 225, 84, 71));//bird
    }
}
void text() {
    gameovertext.setFont(font);           //gameovertext
    gameovertext.setCharacterSize(60);
    gameovertext.setStyle(sf::Text::Bold);
    gameovertext.setFillColor(sf::Color::White);
    gameovertext.setOrigin(600, 300);
    gameovertext.setPosition(850.0, 375.0);

    //score
    for (int i = 1; i < 6; i++) {
        scoreText[i].setPosition(1160 - (i * 30), 20);
        scoreText[i].setFont(font);
        scoreText[i].setCharacterSize(24);
        scoreText[i].setFillColor(Color::Black);
        scoreText[i].setScale(0.9, 0.9);

    }

    //high score
    for (int j = 1; j < 6; j++) {
        highscoreText[j].setPosition(980 - (j * 30), 0);
        highscoreText[j].setFont(font);
        highscoreText[j].setCharacterSize(24);
        highscoreText[j].setFillColor(Color::Black);
        highscoreText[j].setScale(0.9, 0.9);

    }


    HI.setString("HI");                    //hi
    HI.setPosition(757, 22);
    HI.setScale(0.9, 0.9);
    HI.setFillColor(Color::Black);

}
void set_color() {
    HI.setFillColor(Color(100, 100, 100));
    for (int i = 1; i < 6; i++) {
        highscoreText[i].setFillColor(Color(100, 100, 100));
        scoreText[i].setFillColor(Color(100, 100, 100));
    }
}
void checking_mouse_position(Vector2i mousepos1, MOUSE& mouse) {
    if (mousepos1.x > 482 && mousepos1.x < 662 && mousepos1.y>80 && mousepos1.y < 155) {
        //start sound
        mouse.on_first_button = true;

    }
    else if (mousepos1.x > 482 && mousepos1.x < 662 && mousepos1.y>175 && mousepos1.y < 241) {
        //audio sound

        mouse.on_second_button = true;

    }
    else if (mousepos1.x > 482 && mousepos1.x < 662 && mousepos1.y>264 && mousepos1.y < 330) {
        //quit sound

        mouse.on_third_button = true;

    }
    else {
        mouse.on_first_button = false;
        mouse.on_second_button = false;
        mouse.on_third_button = false;
    }
}

//dino
void dino_animation(bool& jumping, int& number_of_same_rect, Sprite& dino) {
    if (!jumping) {

        dino.setPosition(dino.getPosition().x, 290);

        if (number_of_same_rect == 0) { //in the begin of the game
            dino.setTextureRect(IntRect(88 * 2, 0, 88, 95));
        }
        if (number_of_same_rect % 4 != 0) {    //show the same dino rect 3 times
            dino.setTextureRect(IntRect(88 * 2, 0, 88, 95));
            number_of_same_rect++;
        }
        else {   //show the other same dino rect 3 times
            for (int i = 0; i < 4; i++) {
                dino.setTextureRect(IntRect(88 * 3, 0, 88, 95));
            }
            number_of_same_rect++;
        }
        if (dino.getPosition().x < 200)
            dino.move(4, 0);
    }
}
void dino_jumping(bool& jumping, float& jumpVelocity, float& gravity, Sprite& dino) {
    if (((Keyboard::isKeyPressed(Keyboard::Space))) && !jumping) {
        jumping = true;
        jumpVelocity = -28.0;
        jumpsound.play();
    }
    else if ((Keyboard::isKeyPressed(Keyboard::Up)) && !jumping) {
        jumping = true;
        jumpVelocity = -28.0;
        jumpsound.play();
    }

    if (jumping) {
        dino.setTextureRect(IntRect(0, 0, 88, 95));
        dino.move(0, jumpVelocity);
        jumpVelocity += gravity;
        if (dino.getPosition().y >= 290) {
            dino.setPosition(dino.getPosition().x, 290);
            jumping = false;
            jumpVelocity = 0.0;
        }
    }
}
void dino_down(int& number_of_same_rect_down, bool jumping, Sprite& dino) {
    if (((Keyboard::isKeyPressed(Keyboard::Down))) && !jumping) {
        //upload down dino
        dino.setPosition(dino.getPosition().x, 330);

        if (number_of_same_rect_down == 0) {     //in the begin of the game
            dino.setTextureRect(IntRect(0, 95, 119, 61));
        }
        if (number_of_same_rect_down % 4 != 0) {  //show the same dino rect 3 times
            dino.setTextureRect(IntRect(0, 95, 119, 61));
            number_of_same_rect_down++;
        }
        else {     //show the other same dino rect 3 times
            for (int i = 0; i < 4; i++) {
                dino.setTextureRect(IntRect(119, 95, 119, 61));
            }
            number_of_same_rect_down++;
        }
    }
}

//enemy
void set_pos_of_enemy(Sprite enemy[], int frametime, int& bird_rect, int& time_to_show_enemy, int treespeed) {
    if (frametime % time_to_show_enemy == 0) {

        int random_index = rand() % 8;
        int randpos = (rand() % 200) + 1200;
        int randpos_y_axis = (rand() % 105) + 200;

        if (enemy[random_index].getPosition().x > 1200 || enemy[random_index].getPosition().x < -84) //if it is out of th screen
        {
            if (random_index < 3) {
                enemy[random_index].setPosition(randpos, 310);
            }
            else if (random_index == 7 && frametime > 300) {
                enemy[random_index].setPosition(randpos, randpos_y_axis);
            }
            else if (random_index > 2 && random_index < 7) {
                enemy[random_index].setPosition(randpos, 288);

            }
        }

        if (treespeed > 10) {
            time_to_show_enemy = 30;
        }

    }
}
void view_of_the_bird(Sprite enemy[], int& bird_rect, int frametime) {
    if (frametime > 300) {
        enemy[7].setTextureRect(IntRect(bird_rect * 84, 225, 84, 71));
        bird_rect++;
        bird_rect %= 6;
    }
}

//background
void ckeck_if_out_screen(Sprite array[], int i) {
    if (array[i].getPosition().x <= -1200)
        array[i].setPosition(1200, 0);
}

//game over
void gameoverfn(int& menu_option, bool& gameover) {
    for (int i = 0; i < 8; i++)
        if (dino.getGlobalBounds().intersects(enemy[i].getGlobalBounds())) {
            dino.setTextureRect(IntRect(88 * 4, 0, 88, 95));
            gameover = true;
            menu_option = 10;
            collision.play();
        }

}
void if_restart_clicked(int& menu_option, bool& gameover, Vector2i mousepos) {
    if ((Keyboard::isKeyPressed(Keyboard::Key::Space)))
    {
        menu_option = 5;//restart
        gameover = false;
    }
    else if (Mouse::isButtonPressed(Mouse::Left)) {
        if (mousepos.x > 545 && mousepos.x < 545 + 110 && mousepos.y>200 && mousepos.y < 200 + 100) {
            menu_option = 5;//restart
            gameover = false;
        }
    }
}

//score
void High_score_initialization(int& score, Text highscoreText[], int& high_score) {
    int length;
    ifstream infile;
    infile.open("High.txt", ios::binary);

    infile.seekg(0, ios::end); // put the "cursor" at the end of the file
    length = infile.tellg();// find the position of the cursor
    if (length == 0) {
        put_score_in_file(score);
        put_file_in_highscore_Text(highscoreText, high_score);
    }
    else {
        put_file_in_highscore_Text(highscoreText, high_score);
    }

}
void put_score_in_file(int& score) {
    ofstream offile;
    offile.open("High.txt", ios::trunc);

    offile << score << '*' << endl;
    offile << Score.ones << '*' << endl;
    offile << Score.tens << '*' << endl;
    offile << Score.hun << '*' << endl;
    offile << Score.tho << '*' << endl;
    offile << Score.tentho << '*' << endl;

}
void put_file_in_highscore_Text(Text highscoreText[], int& high_score) {

    ifstream infile;
    infile.open("High.txt", ios::in);
    vector<string>lines;
    string line;
    while (getline(infile, line, '*')) {
        lines.push_back(line);
    }
    int last_line = lines.size() - 2;
    //save (numbers in the file) into ( high score text)
    for (int i = 0; i < lines.size(); i++) {
        for (int j = 1; j < 6; j++) {
            highscoreText[j].setString(lines[last_line - 5 + j]);//first index= last_line-4, second= last_line-3 ,..., final index= last_line
        }
        high_score = stoi(lines[last_line - 5]); //convert string(lines) to int (high score)
    }
}
void update_highscore(int score,int high_score) {
    if (score > high_score) {

        put_score_in_file(score);
        put_file_in_highscore_Text(highscoreText, high_score);

        for (int j = 1; j < 6; j++) {
            highscoreText[j].setPosition(980 - (j * 30), 0);
        }
    }
}

void update_score(int& score, SCORE& Score, int& high_score, Sound& score_sound, int& scoreindex)
{

    score_incrmnt_and_view(scoreindex, score, temporary_score);
    if (score % 100 == 0 && score > 0 && score_sound.getStatus() == score_sound.Stopped)
    {
        //play sound when score is divisible by 100
        score_sound.play();
    }

}
void score_incrmnt_and_view(int& scoreindex, int& score, int temporary_score) {
    scoreindex++; //control speed
    if (scoreindex >= 10) {//14
        scoreindex = 0;

        temporary_score = score;

        Score.ones = score % 10;
        score /= 10;
        Score.tens = score % 10;
        score /= 10;
        Score.hun = score % 10;
        score /= 10;
        Score.tho = score % 10;
        score /= 10;
        Score.tentho = score % 10;

        score = temporary_score;
        score++;
    }
}
void intscore_to_textscore(SCORE& Score, Text scoreText[]) {
    scoreText[1].setString(to_string(Score.ones));
    scoreText[2].setString(to_string(Score.tens));
    scoreText[3].setString(to_string(Score.hun));
    scoreText[4].setString(to_string(Score.tho));
    scoreText[5].setString(to_string(Score.tentho));
}


//editing volume
void checking_if_volume_out_of_range(Sound checking_sound, bool& volume_over_range, bool& volume_under_range) {
    if (checking_sound.getVolume() >= 100) {
        volume_over_range = true;
    }
    else {
        volume_over_range = false;
    }

    if (checking_sound.getVolume() <= 5) {
        volume_under_range = true;
    }
    else {
        volume_under_range = false;
    }
}
void volume_decrease(bool& volume_under_range) {
    if (volume_under_range == false) {

        checking_sound.setVolume((checking_sound.getVolume()) - 6);
        checking_sound.play();

        menusound.setVolume(checking_sound.getVolume());
        score_sound.setVolume(checking_sound.getVolume());   //score
        jumpsound.setVolume(checking_sound.getVolume());      //jump
        collision.setVolume(checking_sound.getVolume());      //collision

    }
    else if (volume_under_range == true) {
        checking_sound.setVolume(0.01);
        checking_sound.play();
    }
}
void volume_increase(bool& volume_over_range) {
    if (volume_over_range == false) {
        checking_sound.setVolume((checking_sound.getVolume()) + 6);
        checking_sound.play();

        menusound.setVolume(checking_sound.getVolume());
        score_sound.setVolume(checking_sound.getVolume());   //score
        jumpsound.setVolume(checking_sound.getVolume());      //jump
        collision.setVolume(checking_sound.getVolume());      //collision
    }
    else if (volume_over_range == true) {
        checking_sound.setVolume(100);
        checking_sound.play();
    }
}
void change_volume_by_keyboard(bool& volume_under_range, bool& volume_over_range, int& menu_option) {
    if (Keyboard::isKeyPressed(Keyboard::Down)) {
        volume_decrease(volume_under_range);
    }
    else if (Keyboard::isKeyPressed(Keyboard::Up)) {
        volume_increase(volume_over_range);
    }
    else if (Keyboard::isKeyPressed(Keyboard::Escape)) {
        //exit
        menu_option = 0;
    }
}
void change_volume_by_mouse(Vector2i mousepos, bool& volume_under_range, bool& volume_over_range, int& menu_option) {
    if (mousepos.x > 691 && mousepos.x < 738 && mousepos.y > 161 && mousepos.y < 187) {
        volume_increase(volume_over_range);
    }
    if (mousepos.x > 691 && mousepos.x < 738 && mousepos.y > 197 && mousepos.y < 221) {
        volume_decrease(volume_under_range);
    }
    if (mousepos.x > 707 && mousepos.x < 761 && mousepos.y > 81 && mousepos.y < 126)
        //exit
        menu_option = 0;

}
