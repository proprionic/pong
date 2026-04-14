#include <iostream>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

int main() {


    float base_speed = 300.f;
    float sprint_cooldown = 30.f;
    float sprint_time_left = 15.f;
    float duration = 2.f;
    float multiplier = 2.f;
    float enemy_offset = 20.f;
    float cooldown_left = 0.f;
    float speed = base_speed;
    float ball_speed = 400.f;
    float startDelay = 1.0f;
    float delayLeft = 0.f;
    
    bool can_sprint = true;
    bool is_sprinting = false;
    bool ballActive = true;
    int scored;
    int pScore = 0;
    int eScore = 0; 

    RenderWindow window(VideoMode({1200,720}), "Pong");
    Vector2u size = window.getSize();
    Clock clock;
    Font font; 
    

    if (!font.openFromFile("assets/FiraCode-Regular.ttf"))
    {
        cout << "Error: Font not found." << endl;
        return -1;
    }

    
    Text playerText(font);
    Text enemyText(font);

    
    playerText.setCharacterSize(40);
    playerText.setPosition({size.x * 0.25f, 20.f});
    enemyText.setCharacterSize(40);
    enemyText.setPosition({size.x * 0.75f, 20.f});

    
    
    
    
    RectangleShape playerPaddle({25.f, 150.f});
    RectangleShape enemyPaddle({25.f, 150.f});

    enemyPaddle.setPosition({
        size.x - 25.f,
        size.y / 2.f
    });

    CircleShape ball(20.f);
    float r = ball.getRadius();
    ball.setPosition({
        (size.x / 2.f) - r,
        (size.y / 2.f) - r
    });

    ballActive = false;
    delayLeft = startDelay;

    Vector2f velocity = {-1.f, 0.f};
    float ballDir;



    Vector2f playerPos = playerPaddle.getPosition();

    // Start the game loop
    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();
        float ballY = ball.getPosition().y;
        float enemyY = enemyPaddle.getPosition().y;

        playerText.setString("Player: " + std::to_string(pScore));
        enemyText.setString("Enemy: " + std::to_string(eScore));
        

        // Process events
        while (const std::optional event = window.pollEvent())
        {
            // Close window: exit
            if (event->is<Event::Closed>())
                window.close();
        }
 

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) && can_sprint)
    {
        is_sprinting = true;
        can_sprint = false;
        sprint_time_left = duration;
        
    }

    if (is_sprinting)
    {
        speed = base_speed * multiplier;
        sprint_time_left -= deltaTime;

        if (sprint_time_left <= 0)
        {
            is_sprinting = false;
            speed = base_speed;
            cooldown_left = sprint_cooldown;
            
        }
    
   

    }

    
    if (!ballActive)
    {
        delayLeft -= deltaTime;

        if (delayLeft <= 0)
        {
            ballActive = true;
        }
    }
    
    if (!can_sprint)
    {
        cooldown_left -= deltaTime;

        if (cooldown_left <=0)
        {
            can_sprint = true;
        }
    }
        
    
    if (ballActive)
        ball.move(velocity * ball_speed * deltaTime);


    
    if (ballY > enemyY + enemy_offset)
        enemyPaddle.move({0.f, 200.f * deltaTime});
    else if (ballY < enemyY - enemy_offset)
        enemyPaddle.move({0.f, -200.f * deltaTime});

    if (ballY - )


    
    if (ball.getGlobalBounds().findIntersection(playerPaddle.getGlobalBounds()))
    {
        velocity.x *= -1;   
        float diff = ball.getPosition().y - playerPaddle.getPosition().y;
        velocity.y = diff * 0.01f;
        ball.move({velocity.x * 5.f, velocity.y});
        scored = 1;
        ball_speed += 10.f;

    }

    if (ball.getGlobalBounds().findIntersection(enemyPaddle.getGlobalBounds()))
    {
        velocity.x *= -1;
        float diff = ball.getPosition().y - enemyPaddle.getPosition().y;
        velocity.y = diff * 0.01f;
        ball.move({velocity.x * 5.f, velocity.y});
        scored = 0;
        ball_speed += 10.f;
    }

    if (ball.getPosition().y <= 0 || ball.getPosition().y >= size.y - 2*r)
    {
        velocity.y *= -1;
    }

    if (ball.getPosition().x <= 0 || ball.getPosition().x >= size.x)
    {

        ball.setPosition({
            (size.x / 2.f) - r,
            (size.y / 2.f) - r
        });
        // velocity = {-1.f, 0.f}; // Make it accurate

        if (scored == 1) // if player scores ball goes to enemy 
        {
            velocity = {+1.f, 0.f};
            pScore++;
        }
            
        if (scored == 0) // if enemy scores ball goes to player
        {
            velocity = {-1.f, 0.f};
            eScore++;
        }
            
        ballActive = false;
        delayLeft = startDelay;
        
    }

    if (playerPaddle.getPosition().y <= 0)
    {
        playerPaddle.setPosition({playerPaddle.getPosition().x, 0});
    }

    if (playerPaddle.getPosition().y > size.y - playerPaddle.getSize().y)
    {
        playerPaddle.setPosition({playerPaddle.getPosition().x, size.y - playerPaddle.getSize().y});
    }

    if (enemyPaddle.getPosition().y <= 0)
    {
        enemyPaddle.setPosition({enemyPaddle.getPosition().x, 0});
    }

    if (enemyPaddle.getPosition().y > size.y - playerPaddle.getSize().y)
    {
        enemyPaddle.setPosition({enemyPaddle.getPosition().x, size.y - enemyPaddle.getSize().y});
    }
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        playerPaddle.move({0.f, -speed * deltaTime});
        

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        playerPaddle.move({0.f, speed * deltaTime});
        

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
        cout << "enemy score: " << eScore << endl;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
        cout << "player score: " << pScore << endl;
        



        // Clear screen
        window.clear();
 
       
        window.draw(playerText);
        window.draw(enemyText);
        window.draw(playerPaddle);
        window.draw(enemyPaddle);
        window.draw(ball);


        // Update the window
        window.display();
    }
}
