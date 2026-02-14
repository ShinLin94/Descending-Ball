#include "Cube.hpp"

Cube::Cube(){
    _xDir = 0;
    _yDir = 0;
    _cube.setPosition(480,480);
    _cube.setSize(sf::Vector2f(20, 20));
}

Cube::Cube(int posX, int posY){
    _xDir = 0;
    _yDir = 0;
    _cube.setPosition(posX,posY);
    _cube.setSize(sf::Vector2f(20, 20));
    _cube.setFillColor(sf::Color(150, 50, 200));
}

double Cube::getXDir() const {
    return _xDir;
}

void Cube::setXDir(double x) {
    _xDir = x;
}

double Cube::getYDir() const {
    return _yDir;
}

void Cube::setYDir(double y) {
    _yDir = y;
}

double Cube::getFall() const {
    return _FALL;
}

sf::FloatRect Cube::getBounds() const {
    return _cube.getGlobalBounds();
}

int Cube::collision(const Block& BLOCK) {
    if(_cube.getGlobalBounds().intersects(BLOCK.getBounds())){
        if(abs(_cube.getGlobalBounds().left+_cube.getGlobalBounds().width-BLOCK.getBounds().left)<1.001
            && ( _cube.getGlobalBounds().top-BLOCK.getBounds().top<15 || BLOCK.getBounds().top-_cube.getGlobalBounds().top<20)){
            //hit smth on right
            if(_xDir>0) _xDir = 0;
        }
        if(abs(_cube.getGlobalBounds().left-(BLOCK.getBounds().left+BLOCK.getBounds().width))<1.001
            && ( _cube.getGlobalBounds().top-BLOCK.getBounds().top<15 || BLOCK.getBounds().top-_cube.getGlobalBounds().top<20)){
            //hit somthing on left
            if(_xDir<0) _xDir = 0;
        }
        if(abs(_cube.getGlobalBounds().top+_cube.getGlobalBounds().height-BLOCK.getBounds().top)<1.01
            && ( _cube.getGlobalBounds().left-BLOCK.getBounds().left<BLOCK.getBounds().width-1 || BLOCK.getBounds().left-_cube.getGlobalBounds().left<=20 )){
            //hit smth on bottom
            if(BLOCK.getState()==3){
                if(_xDir == 0.08){
                    _xDir = 0.12;
                }else if(_xDir == -0.08){
                    _xDir = -0.04;
                }else if(_xDir == 0){
                    _xDir = 0.04;
                }
            }
            if(BLOCK.getState()==4){
                if(_xDir == 0.08){
                    _xDir = 0.04;
                }else if(_xDir == -0.08){
                    _xDir = -0.12;
                }else if(_xDir == 0){
                    _xDir = -0.04;
                }
            }
            _yDir = BLOCK.getYDir();
        }else{
            _yDir = _FALL;
        }
        return 1;
    }
    return 0;
}


void Cube::draw(sf::RenderWindow &window){
    window.draw( _cube );
}

void Cube::updatePosition(){
    double xPos = _cube.getPosition().x;
    double yPos = _cube.getPosition().y;

    _cube.setPosition(xPos+_xDir, yPos+_yDir);
}