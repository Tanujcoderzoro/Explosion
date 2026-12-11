#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <cstdlib>


struct Particle {
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float life = 1.0f;
    float maxLife = 1.0f;
};

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Particle Explosion");
    window.setFramerateLimit(60);

    std::vector<Particle> particles;

  
    auto spawnExplosion = [&](float x, float y, sf::Color color) {
        for (int i = 0; i < 80; i++) {
            Particle p;
            p.shape.setRadius(2 + rand() % 4); // Random size 2-5
            p.shape.setFillColor(color);
            p.shape.setPosition({x, y});

           
            float angle = (rand() % 360) * 3.14159f / 180.f;
            float speed = 50 + rand() % 300; 
            p.velocity = {std::cos(angle) * speed, std::sin(angle) * speed};

            p.maxLife = 0.5f + (rand() % 100) / 100.f; 
            p.life = p.maxLife;
            particles.push_back(p);
        }
    };

    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                sf::Color colors[] = {sf::Color::Red, sf::Color::Yellow, sf::Color::Cyan, sf::Color::Magenta, sf::Color::Green};
                sf::Color c = colors[rand() % 5];
                spawnExplosion((float)mouse->position.x, (float)mouse->position.y, c);
            }

            
            if (auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::E) {
                    spawnExplosion(400, 300, sf::Color::Yellow);
                }
            }
        }

        
        for (int i = particles.size() - 1; i >= 0; i--) {
            Particle& p = particles[i];

            p.life -= dt;
            if (p.life <= 0) {
                particles.erase(particles.begin() + i);
                continue;
            }

          
            p.velocity.y += 400 * dt;
          
            p.velocity *= (1 - 1.5f * dt);

            p.shape.move(p.velocity * dt);

          
            float alpha = (p.life / p.maxLife) * 255;
            sf::Color col = p.shape.getFillColor();
            col.a = (std::uint8_t)alpha;
            p.shape.setFillColor(col);
        }

        window.clear(sf::Color(20, 20, 30));
        for (auto& p : particles) {
            window.draw(p.shape);
        }
        window.display();
    }
    return 0;
}