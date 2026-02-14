/* CSCI 200: Final Project
 *
 * Author: Shin Lin
 *
 * More complete description here...
 * This project is to make a little game so the player can 
 * control a cube to do down blocks that moves up the screen.
 * 
 * resources used: googling syntax, class slides, office hours
 */

#include "Cube.hpp"
#include "Block.hpp"
#include <SFML/Graphics.hpp>
#include <chrono>
#include <random>
#include <deque>
#include <fstream>
#include <iostream>
#include <iomanip>

int main() {
    int playTime = 0;
    int finalPlayTime = 0;
    int count = 0;
    //reads scoreBoard.txt and saves score and date in a list of pairs
    std::ifstream scoreBoard("scoreBoard.txt");
    if(scoreBoard.fail()){
        std::cerr << "Error opening file." << std::endl;
        return -1;
    }

    int score;
    std::string time;
    std::string title;
    std::deque<std::pair<int, std::string>> scores;
    getline(scoreBoard, title);
    while(scoreBoard >> score){
        getline(scoreBoard, time);
        std::pair<int, std::string> s(score, time);
        scores.push_back(s);
    }
    scoreBoard.close();
    

    //create a window
    sf::RenderWindow window( sf::VideoMode(600, 700), "Fun Game" );
    // create an event object once to store future events
    sf::Event event;
    
    //start initial time
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

    //create random number seed
    std::mt19937 gen(std::chrono::steady_clock::now().time_since_epoch().count()); // Mersenne Twister engine
    // Generates int between 50 and 200 (inclusive) for random block length
    std::uniform_int_distribution<int> blockLength(75, 250);
    // Generates double between 10 and 40 (inclusive) for random y-position
    std::uniform_int_distribution<int> blockYPos(15, 55); 
    // Generates double between 0 and 400 (inclusive) for random x-position arguemnets 
    // (this makes some blocks to go out of window range but its okay)
    std::uniform_int_distribution<int> blockXPos(0, 400);
    // Generates double between 1 and 8 (inclusive) for state probability
    std::uniform_real_distribution<double> distrState(1, 12);

    //create a list of blocks
    std::deque<Block> blocks;
    for(unsigned int i=0; i<10; i++){
        int x = blockXPos(gen);
        int y = blockYPos(gen)+i*70;
        int len = blockLength(gen);
        int state = distrState(gen);
        Block bl(x, y, len, state);
        blocks.push_back(bl);
    }
    //create a Cube
    int x = blocks.at(7).getBounds().left+0.5*blocks.at(7).getBounds().width;
    int y = blocks.at(7).getBounds().top-20;
    Cube cube(x,y);



    // while the window is open
    while( window.isOpen() ) {
        // clear any existing contents
        window.clear();

        /////////////////////////////////////
        // BEGIN DRAWING HERE
        for(unsigned int i=0; i<blocks.size(); i++){
            blocks.at(i).draw(window);
        }
        cube.draw(window);
        
        //if game over display frowny face and write playtime to scoreBoard
        if( cube.getBounds().top>760 || cube.getBounds().top<-20 ){
            //set cube out of bounds
            cube.setYDir(1000);
            cube.updatePosition();

            sf::CircleShape face;
            face.setPosition( 50, 100 );
            face.setRadius( 250 );
            face.setFillColor( sf::Color::Yellow );
            window.draw( face );

            sf::CircleShape eye1;
            eye1.setPosition( 170, 250 );
            eye1.setRadius( 30 );
            eye1.setFillColor( sf::Color::Black );
            window.draw( eye1 );

            sf::CircleShape eye2;
            eye2.setPosition( 370, 250 );
            eye2.setRadius( 30 );
            eye2.setFillColor( sf::Color::Black );
            window.draw( eye2 );

            sf::RectangleShape meh(sf::Vector2f(300, 20));;
            meh.setPosition( 150 , 400 );
            meh.setFillColor( sf::Color::Black );
            window.draw( meh );

            if(count==0){
                finalPlayTime = playTime;
                count++;
            }
        }
        //  END  DRAWING HERE
        /////////////////////////////////////
        // display the current contents of the window
        window.display();
        
        /////////////////////////////////////
        // BEGIN EVENT HANDLING HERE
        // check if any events happened since the last time checked
        while( window.pollEvent(event) ) {
            // if event type corresponds to pressing window X
            if(event.type == sf::Event::Closed) {
                // tell the window to close
                window.close();
            }
            //if user presses Q, Esc
            //Left = A; Right = D; Jump = W
            if(event.type == sf::Event::KeyPressed) {
                switch( event.key.code ){
                    case sf::Keyboard::Q:
                        window.close();
                        break;
                    case sf::Keyboard::Escape:
                        window.close();
                        break;
                    case sf::Keyboard::A://left
                        cube.setXDir(-0.08);
                        break;
                    case sf::Keyboard::D://right
                        cube.setXDir(0.08);
                        break;
                    default:
                        break;
                }
            }
        }
        //  END  EVENT HANDLING HERE
        /////////////////////////////////////

        //calculate time elapsed
        std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
        // for every small period of time, check collision and update positions
        if(std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() >= 17){
            //add block
            if(abs(blocks.at(0).getBounds().top)<0.001){
                Block block(blockXPos(gen), blockYPos(gen)+blocks.at(blocks.size()-1).getBounds().top+65, blockLength(gen), distrState(gen));
                blocks.push_back(block);
            }
            //get rid of the block that's going out of the top
            if(blocks.at(0).getBounds().top+15<=0){
                blocks.pop_front();
            }
            //update position of each block and check for collisions and change x,y dir accordingly
            int count = 0;
            for(unsigned i=0; i<blocks.size(); i++){
                blocks.at(i).updatePosition();                
                count += cube.collision(blocks.at(i));
            }
            //if there is no collision, set cube to free fall
            if(count==0) cube.setYDir(cube.getFall());
            cube.updatePosition();
        }
        playTime += std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count();
        begin = end;
    }
    //write to file with new score
    std::ofstream newScores("scoreBoard.txt");
    if(newScores.fail()){
        std::cerr << "Error opening file." << std::endl;
        return -1;
    }
    //insert new score into old scores, from highest to lowest
    time_t timestamp;
    std::time(&timestamp);
    if(scores.size()==0){
        std::string space = "             ";
        std::string temp = space + ctime(&timestamp);
        std::pair<int, std::string> add(finalPlayTime,temp);
        scores.push_back(add);
    }else{
        int count = 0;
        std::deque<std::pair<int, std::string>>::iterator it = scores.begin();
        std::string space = "             ";
        std::string temp = space + ctime(&timestamp);
        std::pair<int, std::string> add(finalPlayTime,temp);    
        for(;it<scores.end(); it++){
            if(it->first <= finalPlayTime){
                count++;
                scores.insert(it,add);
                break;
            }
            it++;
        }
        if(count==0){
            scores.push_back(add);
        }
    }
    std::cout << "size" << scores.size() << std::endl << "final play time: " << finalPlayTime << std::endl;

    newScores << title << std::endl;
    for(unsigned int i=0; i<scores.size()-1; i++){
        newScores << scores.at(i).first << scores.at(i).second << std::endl;
    }
    newScores << scores.at(scores.size()-1).first << scores.at(scores.size()-1).second;


    return 0;
}