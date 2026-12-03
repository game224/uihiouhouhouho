#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

struct GameStyle {
    std::string name;
    std::vector<std::string> worlds;
    std::vector<std::string> enemies;
    std::vector<std::string> missions;
    std::vector<std::string> rewards;
    std::vector<std::string> openings;
};

struct Game {
    std::string genre;
    std::string world;
    std::string enemy;
    std::string objective;
    std::string reward;
    std::string opening;
    int health = 100;
    int enemyHealth = 60;
    int enemyMaxHealth = 60;
    int potions = 2;
    int turns = 0;
    int enemyDamage = 10;
};

std::mt19937 rng(std::random_device{}());

const std::vector<GameStyle>& styles() {
    static const std::vector<GameStyle> all = {
        {"Fantasy Quest",
         {"a moonlit forest", "an ancient volcano", "a kingdom hidden in the clouds", "a ruined castle"},
         {"a shadow beast", "a mischievous goblin king", "a mutant dragon", "the cursed knight"},
         {"find the lost energy core", "rescue the missing village elder", "recover the crystal map", "protect the village until sunrise"},
         {"a legendary sword", "a cloak of invisibility", "a pocket dragon", "a mysterious new hat"},
         {"A forgotten prophecy has begun to come true", "A village bell rings out across the valley", "A strange light appears beyond the old ruins"}},
        {"Space Survival",
         {"a drifting space station", "the red deserts of Mars", "an abandoned moon base", "a ship lost beyond the stars"},
         {"a rogue robot", "an alien guardian", "a space pirate captain", "a swarm of plasma drones"},
         {"recover the station's oxygen core", "rescue the stranded explorer", "stop the reactor from overheating", "send a distress signal before dawn"},
         {"a pocket-sized spaceship", "a star map to a safe planet", "a trusty robot companion", "a shiny meteorite"},
         {"The ship's warning lights flash to life", "A mysterious signal crackles through your radio", "The engines stop just as the stars go dark"}},
        {"Cyberpunk Heist",
         {"a neon city", "a high-security sky tower", "the underground market", "a rain-soaked robot district"},
         {"a corporate security chief", "a rogue combat android", "a master hacker", "a swarm of security drones"},
         {"steal the encrypted data chip", "free the hackers held in the tower", "disable the city's surveillance grid", "escape with the prototype"},
         {"a fortune in digital credits", "a custom hoverboard", "a legendary hacker badge", "the city's secret access codes"},
         {"A glitch reveals a secret door in the city network", "Your contact sends one last encrypted message", "Every screen in the district suddenly shows your face"}},
        {"Monster Hunter",
         {"a frozen wasteland", "a forgotten underwater lab", "a mysterious island", "a misty mountain pass"},
         {"a giant slime", "an ancient sea serpent", "a tusked cave beast", "a ferocious storm bird"},
         {"track the beast before it reaches town", "gather a cure from the monster's lair", "protect the researchers until sunrise", "find out why the creatures are fleeing"},
         {"a trophy forged from monster scales", "a lifetime supply of healing berries", "a loyal baby monster", "the hunter's golden compass"},
         {"Fresh tracks lead away from the village", "The forest goes silent all at once", "A distant roar shakes the ground beneath your feet"}}
    };
    return all;
}

template <typename T>
const T& pick(const std::vector<T>& choices) {
    std::uniform_int_distribution<std::size_t> dist(0, choices.size() - 1);
    return choices[dist(rng)];
}

int randomInt(int low, int high) {
    std::uniform_int_distribution<int> dist(low, high);
    return dist(rng);
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int readChoice(const std::string& prompt, int low, int high) {
    while (true) {
        const std::string input = readLine(prompt);
        try {
            std::size_t used = 0;
            const int choice = std::stoi(input, &used);
            if (used == input.size() && choice >= low && choice <= high) return choice;
        } catch (...) {
            // Explain the expected input below and ask again.
        }
        std::cout << "Please enter a number from " << low << " to " << high << ".\n";
    }
}

Game createGame(int styleIndex, const std::string& idea, int difficulty) {
    const GameStyle& style = styles().at(static_cast<std::size_t>(styleIndex));
    Game game;
    game.genre = style.name;
    game.world = pick(style.worlds);
    game.enemy = pick(style.enemies);
    game.objective = idea.empty() ? pick(style.missions) : idea;
    game.reward = pick(style.rewards);
    game.opening = pick(style.openings);
    game.enemyMaxHealth = 45 + difficulty * 18 + randomInt(0, 12);
    game.enemyHealth = game.enemyMaxHealth;
    game.enemyDamage = 5 + difficulty * 3 + randomInt(0, 4);
    return game;
}

void printGame(const Game& game, int difficulty) {
    static const std::vector<std::string> difficultyNames = {"Story", "Normal", "Challenge"};
    std::cout << "\n========================================\n"
              << "          YOUR NEW ADVENTURE            \n"
              << "========================================\n"
              << "Genre: " << game.genre << " | Difficulty: " << difficultyNames.at(static_cast<std::size_t>(difficulty)) << "\n\n"
              << game.opening << ". You wake up in " << game.world << ".\n"
              << "Mission: " << game.objective << ".\n"
              << "Final boss: " << game.enemy << " (" << game.enemyMaxHealth << " HP)\n"
              << "Prize: " << game.reward << "\n"
              << "\nCan you complete the mission?\n";
}

void play(Game game) {
    std::cout << "\nCommands: 1 = attack, 2 = use potion, 3 = check status, 4 = give up\n";
    while (game.health > 0 && game.enemyHealth > 0) {
        std::cout << "\nYou: " << game.health << " HP | Potions: " << game.potions
                  << " | Boss: " << game.enemyHealth << "/" << game.enemyMaxHealth
                  << " HP | Turn " << game.turns + 1 << "\n";
        const int action = readChoice("> ", 1, 4);
        if (action == 4) {
            std::cout << "You retreat to plan another adventure.\n";
            return;
        }
        if (action == 3) {
            std::cout << "Mission: " << game.objective << ". Your reward will be " << game.reward << ".\n";
            continue;
        }
        if (action == 2) {
            if (game.potions == 0) {
                std::cout << "You're out of potions! Choose another action.\n";
                continue;
            }
            const int healed = std::min(30, 100 - game.health);
            --game.potions;
            game.health += healed;
            std::cout << "You use a potion and recover " << healed << " HP.\n";
        } else {
            const int damage = randomInt(12, 24);
            game.enemyHealth = std::max(0, game.enemyHealth - damage);
            std::cout << "You strike " << game.enemy << " for " << damage << " damage!\n";
        }
        ++game.turns;
        if (game.enemyHealth > 0) {
            const int damage = randomInt(std::max(1, game.enemyDamage - 3), game.enemyDamage + 4);
            game.health = std::max(0, game.health - damage);
            std::cout << game.enemy << " hits you for " << damage << " damage.\n";
        }
    }

    if (game.health > 0) {
        std::cout << "\nVictory! You completed the mission and earned " << game.reward << "!\n"
                  << "Adventure finished in " << game.turns << " turns.\n";
    } else {
        std::cout << "\nGame over! The mission remains unfinished, but a new adventure awaits.\n";
    }
}

} // namespace

int main() {
    std::cout << "========================================\n"
              << "        4-STYLE AI GAME MAKER           \n"
              << "========================================\n"
              << "Build a fresh mini-adventure with the procedural game maker!\n";

    while (true) {
        std::cout << "\nChoose a game style:\n";
        for (std::size_t i = 0; i < styles().size(); ++i) {
            std::cout << i + 1 << ". " << styles()[i].name << "\n";
        }
        const int style = readChoice("> ", 1, static_cast<int>(styles().size())) - 1;
        std::string idea = readLine("Give the AI a mission idea (or press Enter for a random one): ");
        if (idea.size() > 120) idea.resize(120);
        const int difficulty = readChoice("Difficulty: 1. Story  2. Normal  3. Challenge\n> ", 1, 3) - 1;

        std::cout << "\nGenerating your world";
        for (int i = 0; i < 3; ++i) std::cout << ".";
        std::cout << " Done!\n";
        Game game = createGame(style, idea, difficulty);
        printGame(game, difficulty);
        play(game);

        const std::string again = readLine("Make another game? (y/n): ");
        if (again.empty() || (again[0] != 'y' && again[0] != 'Y')) break;
    }

    std::cout << "Thanks for playing. Keep creating!\n";
    return 0;
}
