#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <math.h>
#include <memory>

#define WIDTH 1920
#define HEIGHT 1080
#define RAYNUM 500
#define PI 3.14159265359


double start_point_x, start_point_y;

double end_point_x,end_point_y;


sf::Vector2i tempPos = sf::Vector2i(0,0);

float diffx = 0, diffy = 0;
int grabbing = -1;
double dt;
double fpsTimer = 0.2f;
sf::Font font;
sf::Clock dtClock;
sf::Text fpsInd;

std::vector<std::shared_ptr<sf::CircleShape>> entities;

std::shared_ptr<sf::CircleShape> light;
std::shared_ptr<sf::CircleShape> obs = std::make_shared<sf::CircleShape>(270);
std::shared_ptr<sf::CircleShape> obs2 = std::make_shared<sf::CircleShape>(50);
std::vector<sf::VertexArray> rays;


bool endOfScreen(double &x, double &y)
{
    return (x<0 || x>WIDTH) || (y<0 || y>HEIGHT);
}
bool objectHit(double &x, double &y)
{
    for (int i=0;i < entities.size();i++)
    {
        float dist = sqrt(((x - entities[i]->getPosition().x) * (x - entities[i]->getPosition().x)) + ((y - entities[i]->getPosition().y) * (y - entities[i]->getPosition().y)));
        if (dist <= entities[i]->getRadius())
        {
            return true;
        }
        
    }

    return false;
}

void grab(sf::Window *window)
{
    // still experimental it will be changed (graph mechanic)
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        sf::Vector2i mousePos = sf::Mouse::getPosition(*window);

        for (int entity = 0;entity < entities.size();entity++)
        {
            sf::Vector2f shapePos = entities[entity]->getPosition();

            float dist = sqrt((shapePos.x - mousePos.x) * (shapePos.x - mousePos.x) + (shapePos.y - mousePos.y) * (shapePos.y - mousePos.y));
            if (dist <= entities[entity]->getRadius() && grabbing < 0)
            {
                grabbing = entity;
                diffx = shapePos.x - (float)mousePos.x;
                diffy = shapePos.y - (float)mousePos.y;
            }

        }

        if (grabbing >= 0)
        {
            entities[grabbing]->setPosition(mousePos.x + diffx, mousePos.y + diffy);
        }


    }
    else { grabbing = -1; }
}

void rayVisual()
{
    for (int i = 0; i < RAYNUM ; i++)
    {
        int rayLength = light->getRadius()+1;
        int start = light->getRadius() + 1;
        start_point_x= light->getPosition().x + start * cos((2 * i * PI / RAYNUM)), start_point_y= light->getPosition().y - start * sin((2 * i * PI / RAYNUM));
        end_point_x = light->getPosition().x + rayLength * cos((2 * i * PI / RAYNUM)), end_point_y = light->getPosition().y - rayLength * sin((2 * i * PI / RAYNUM) );
        //start point
        rays[i][0].position = sf::Vector2f(start_point_x, start_point_y);

        //end point
        while (!endOfScreen(end_point_x,end_point_y))
        {
            if (objectHit(end_point_x, end_point_y))
            {
                break;
            }
            rayLength+=5;
            end_point_x = light->getPosition().x + rayLength * cos(2 * i * PI / RAYNUM);
            end_point_y = light->getPosition().y - rayLength * sin(2 * i * PI / RAYNUM);
        }
        
        rays[i][1].position = sf::Vector2f(end_point_x,end_point_y);
        
    }
}




void FpsInd()
{
    int fps = 1 / dt;
    if (fpsTimer > 0)
    {
        fpsTimer -= dt;
    }
    else
    {
        fpsInd.setString(std::to_string(fps));
        fpsTimer = 0.2f;
    }

    fpsInd.setFont(font);

}

std::shared_ptr<sf::CircleShape> lightObject(){
    std::shared_ptr<sf::CircleShape> obj =std::make_shared<sf::CircleShape>(10);
    obj->setOrigin(obj->getRadius(), obj->getRadius());
    obj->setFillColor(sf::Color::Yellow);
    obj->setOutlineThickness(3);
    obj->setPosition(100, 500);
    entities.push_back(obj);
    return obj;
}


int main()
{   

    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "RayCaster",sf::Style::Fullscreen);
    font.loadFromFile("OpenSans-Regular.ttf");

    light = lightObject();

    

    obs->setOrigin(obs->getRadius() , obs->getRadius());
    obs->setFillColor(sf::Color::White);
    obs->setPosition(640, 360);
    entities.push_back(obs);

    obs2->setOrigin(obs2->getRadius(), obs2->getRadius());
    obs2->setFillColor(sf::Color::White);
    obs2->setPosition(640, 360);
    entities.push_back(obs2);

    // rayleri olusturma
    
    for (int i = 0; i < RAYNUM; i++)
    {
        sf::VertexArray ray(sf::Lines,2);
        rays.push_back(ray);
    }
    for (int i = 0; i < RAYNUM; i++)
    {
        rays[i][0].color = sf::Color::Yellow;
        rays[i][1].color = sf::Color::Yellow;
    }


    while (window.isOpen())
    {
    
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            if (event.type == sf::Keyboard::Escape)
            {
                window.close();
            }
            
        }

        dt = dtClock.restart().asSeconds();
        FpsInd();
        rayVisual();
        grab(&window);

        window.clear();
        
        for (int i = 0; i < RAYNUM; i++)
        {
            window.draw(rays[i]);
        }
        for (size_t entity = 0;entity < entities.size();entity++)
        {
            window.draw(*entities[entity]);
        }
        window.draw(fpsInd);

        window.display();
    }


    return 0;
}

