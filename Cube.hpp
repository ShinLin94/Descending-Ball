#ifndef CUBE_H
#define CUBE_H

#include <SFML/Graphics.hpp>
#include <math.h>
#include "Block.hpp"

class Cube{
public:
    /**
     * @brief Construct a new Cube object
     */
    Cube();

    /**
     * @brief Construct a new cube
     * 
     * @param posX sets the cube to start at posX
     * @param posY and posY
     */
    Cube(int posX, int posY);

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
     * @brief set y axis direction
     * 
     * @param y 
     */
    void setYDir(double y);

    /**
     * @brief Get the _FALL
     * 
     * @return double 
     */
    double getFall() const;

    /**
     * @brief get the bound pos
     * 
     * @return sf::FloatRect 
     */
    sf::FloatRect getBounds() const;

    /**
     * @brief check for collision
     * 
     * @param BLOCK 
     * @return int 
     */
    int collision(const Block& BLOCK);

    /**
     * @brief draw the cube
     * 
     * @param window 
     */
    void draw(sf::RenderWindow &window);

    /**
     * @brief update position of cube
     * 
     */
    void updatePosition();

private:
    sf::RectangleShape _cube;
    const double _FALL = 0.06;
    double _xDir;
    double _yDir;

};

#endif