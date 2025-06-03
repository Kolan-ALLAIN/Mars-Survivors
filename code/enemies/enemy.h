#ifndef enemies_h
#define enemies_h

// Énumération pour catégoriser les types d'ennemis, comme dans le diagramme.
enum class EnemyCategory {
    NORMAL,
    FLYING,
    BOSS
};

class Enemy {
protected:
    double x, y;          // Position
    int width, height;    // Dimensions
    int hp;               // Points de vie actuels
    int maxHp;            // Points de vie maximum
    int speed;            // Vitesse de déplacement
    int damage;           // Dégâts infligés par l'ennemi
    EnemyCategory category; // Catégorie de l'ennemi

public:
    Enemy(int startX, int startY, int w, int h, int health, int spd, int dmg, EnemyCategory cat);

    virtual ~Enemy() = default;

    // Méthode virtuelle pure pour la logique de mise à jour (mouvement, attaque, etc.).
    // Doit être implémentée par chaque classe d'ennemi spécifique.
    // dt = deltaTime, le temps écoulé depuis la dernière frame.
    virtual void update(double dt) = 0;

    void receiveDamage(int amount);
    bool isDead() const;
    int getHp() const;
    int getMaxHp() const;
    double getX() const;
    double getY() const;
    int getW() const;
    int getH() const;
};

#endif // ENEMY_H
