#include <algorithm>
#include <cctype>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

struct Game {
    std::string genre;
    std::string world;
    std::string enemy;
    std::string objective;
    std::string reward;
    int health = 100;
    int enemyHealth = 60;
    int turns = 0;
};

std::mt19937 rng(std::random_device{}());

std::string pick(const std::vector<std::string>& choices) {
    std::uniform_int_distribution<std::size_t> dist(0, choices.size() - 1);
    return choices[dist(rng)];
}

int randomInt(int low, int high) {
    std::uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

Game createGame(int style, const std::string& idea) {
    static const std::vector<std::string> genres = {
        "Fantasy Quest", "Space Survival", "Cyberpunk Heist", "Monster Hunter"
    };
    static const std::vector<std::string> worlds = {
        "a moonlit forest", "a drifting space station", "a neon city", "an ancient volcano",
        "a frozen wasteland", "a forgotten underwater lab", "a mysterious island"
    };
    static const std::vector<std::string> enemies = {
        "a rogue robot", "a shadow beast", "a space pirate captain", "a giant slime",
        "a mutant dragon", "an alien guardian", "a mischievous goblin"
    };
    static const std::vector<std::string> objectives = {
        "find the lost energy core", "rescue the stranded explorer", "recover the crystal map",
        "escape before the reactor overloads", "protect the village until sunrise"
    };
    static const std::vector<std::string> rewards = {
        "a legendary sword", "a pocket-sized spaceship", "the world's best sandwich",
        "a shiny trophy", "a mysterious new hat"
    };

    Game game;
    game.genre = genres.at(static_cast<std::size_t>(style));
    game.world = pick(worlds);
    game.enemy = pick(enemies);
    game.objective = idea.empty() ? pick(objectives) : idea;
    game.reward = pick(rewards);
    game.enemyHealth = randomInt(50, 80);
    return game;
}

void play(Game game) {
    std::cout << "\n=== YOUR AI-GENERATED GAME ===\n"
              << "Genre: " << game.genre << "\n"
              << "World: You wake up in " << game.world << ".\n"
              << "Mission: " << game.objective << ".\n"
              << "Final boss: " << game.enemy << " (" << game.enemyHealth << " HP)\n"
              << "Prize: " << game.reward << "\n"
              << "Type 1 to attack, 2 to heal, or 3 to quit.\n";

    while (game.health > 0 && game.enemyHealth > 0) {
        std::cout << "\nYou: " << game.health << " HP | Boss: " << game.enemyHealth
                  << " HP | Turn " << game.turns + 1 << "\n> ";
        std::string input;
        if (!(std::cin >> input)) return;
        if (input == "3") {
            std::cout << "You left the adventure.\n";
            return;
        }
        if (input == "2") {
            const int healed = std::min(25, 100 - game.health);
            game.health += healed;
            std::cout << "You used a healing potion and recovered " << healed << " HP.\n";
        } else if (input == "1") {
            const int damage = randomInt(12, 24);
            game.enemyHealth = std::max(0, game.enemyHealth - damage);
            std::cout << "You strike for " << damage << " damage!\n";
        } else {
            std::cout << "Choose 1, 2, or 3.\n";
            continue;
        }
        ++game.turns;
        if (game.enemyHealth > 0) {
            const int damage = randomInt(5, 15);
            game.health = std::max(0, game.health - damage);
            std::cout << game.enemy << " hits you for " << damage << " damage.\n";
        }
    }

    if (game.health > 0) {
        std::cout << "\nVictory! You completed the mission and earned " << game.reward << "!\n";
    } else {
        std::cout << "\nGame over! The AI can generate you a new adventure.\n";
    }
}

} // namespace

int main() {
    std::cout << "====================================\n"
              << "       4-STYLE AI GAME MAKER         \n"
              << "====================================\n"
              << "Create a fresh, randomized mini-game.\n\n"
              << "Pick a style:\n"
              << "1. Fantasy quest\n"
              << "2. Space survival\n"
              << "3. Cyberpunk heist\n"
              << "4. Monster hunter\n> ";

    std::string choice;
    if (!(std::cin >> choice) || choice.size() != 1 || choice[0] < '1' || choice[0] > '4') {
        std::cout << "Please restart and choose a number from 1 to 4.\n";
        return 0;
    }

    std::cin.ignore(10000, '\n');
    std::cout << "Give the AI a mission idea (or press Enter for a random one): ";
    std::string idea;
    std::getline(std::cin, idea);
    if (idea.size() > 100) idea.resize(100);

    Game game = createGame(choice[0] - '1', idea);
    std::cout << "\nGenerating your world";
    for (int i = 0; i < 3; ++i) std::cout << ".";
    std::cout << " Done!\n";
    play(game);
    return 0;
}
