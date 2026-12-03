#include <iostream>
#include <random>

int main() {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> enemyDamage(5, 12);

    int health = 100;
    int enemyHealth = 60;
    int ammo = 10;

    std::cout << "=== MINI GUN GAME ===\n";

    while (health > 0 && enemyHealth > 0) {
        std::cout << "\nHealth: " << health
                  << " | Enemy: " << enemyHealth
                  << " | Ammo: " << ammo << "\n";
        std::cout << "1. Shoot\n";
        std::cout << "2. Reload\n";
        std::cout << "3. Quit\n> ";

        int choice;
        std::cin >> choice;

        if (choice == 3)
            break;

        if (choice == 2) {
            ammo = 10;
            std::cout << "Reloaded!\n";
        }
        else if (choice == 1) {
            if (ammo <= 0) {
                std::cout << "Out of ammo!\n";
                continue;
            }

            --ammo;
            enemyHealth -= 20;
            std::cout << "Hit! -20 enemy health\n";
        }
        else {
            std::cout << "Invalid choice.\n";
            continue;
        }

        if (enemyHealth > 0) {
            int damage = enemyDamage(rng);
            health -= damage;
            std::cout << "Enemy hits you for " << damage << "\n";
        }
    }

    if (enemyHealth <= 0)
        std::cout << "\nYou win!\n";
    else if (health > 0)
        std::cout << "\nGame ended.\n";
    else
        std::cout << "\nYou lose!\n";

    return 0;
}