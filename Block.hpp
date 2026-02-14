#ifndef Block_H
#define Block_H

#include <SFML/Graphics.hpp>
#include <math.h>

class Block{
public:
    /**
     * @brief Construct a new Block object
     * sets the circle at the center, and initial
     * x,y direction to 0.05 and color white by default
     */
    Block();

    /**
     * @brief Construct a new Block object
     * 
     * @param posX sets the circle to start as posX
     * @param posY and posY
     */
    Block(int posX, int posY, int legnth, int state);

    /**
     * @brief get the x-axis direction
     * 
     * @return double 
     */
    double getXDir() const;

    /**
     * @brief set the x axis direction
     * 
     * @param x 
     */
    void setXDir(double x);

    /**
     * @brief get y axis direction
     * 
     * @return double 
     */
    double getYDir() const;

    /**
     * @brief Get the Bounds(left & top for position and width, length)
     * 
     * @return sf::FloatRect 
     */
    sf::FloatRect getBounds() const;

    /**
     * @brief Get the state of block
     * 
     * @return int 
     */
    int getState() const;

    /**
     * @brief draw the circle
     * 
     * @param window 
     */
    void draw(sf::RenderWindow &window);

    /**
     * @brief update position of circle
     * 
     * @param x change x postion
     * @param y change y position
     */
    void updatePosition();

private:
    sf::RectangleShape _block;
    double _xDir;
    const double _YDIR = -0.05;
    double _xPos;
    double _yPos;
    int _state;

};

#endif