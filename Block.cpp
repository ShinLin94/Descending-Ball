#include "Block.hpp"


Block::Block(){
    _xDir = 0;
    _state = 16;
    _block.setPosition(280,280);
    _block.setSize(sf::Vector2f(100, 15));
    _block.setFillColor(sf::Color(140, 255, 180));
}

Block::Block(int posX, int posY, int length, int state){
    _xPos = posX;
    _yPos = posY;
    _state = state;
    _block.setPosition(_xPos,_yPos);
    _block.setSize(sf::Vector2f(length, 15));
    if(_state==1){
        _xDir = 0.03;
        _block.setFillColor(sf::Color(140, 200, 180));
    }else if(_state==2){
        _xDir = -0.03;
        _block.setFillColor(sf::Color(140, 200, 180));
    }else{
        _xDir = 0;
        _block.setFillColor(sf::Color(140, 200, 180));
        
        if(_state==3){
            _block.setFillColor(sf::Color(225, 200, 140));
        }else if(_state==4){
            _block.setFillColor(sf::Color(140, 255, 80));
        }
    }
}

double Block::getXDir() const {
    return _xDir;
}

void Block::setXDir(double x) {
    _xDir = x;
}

double Block::getYDir() const {
    return _YDIR;
}

sf::FloatRect Block::getBounds() const {
    return _block.getGlobalBounds();
}

int Block::getState() const {
    return _state;
}

void Block::draw(sf::RenderWindow &window){
    window.draw( _block );
}

void Block::updatePosition(){
    _xPos = round(_xPos*100)/100 + _xDir;
    _yPos = round(_yPos*100)/100 + _YDIR;

    _block.setPosition(_xPos, _yPos);
    //_block.move(_xDir,_YDIR);
}