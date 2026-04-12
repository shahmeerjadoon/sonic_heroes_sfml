#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include<iostream>
using namespace sf;
using namespace std;
class Menu {
private:
    const int MAX_MAIN_ITEMS;
    const int MAX_OPTIONS_ITEMS;
    Font font;
    Text mainMenuItems[4];    // Main menu items
    Text optionsMenuItems[4]; // Sub-menu items under "Options" (increased to 4)
    int selectedItemIndex;
    Texture bgTexture;        // Main menu background
    Texture optionsBgTexture; // Options sub-menu background
    Sprite bgSprite;          // Main menu background sprite
    Sprite optionsBgSprite;   // Options sub-menu background sprite
    int screen_x = 1300;
    int screen_y = 876;
    bool soundEffectsOn;
    bool musicOn;        // Track music state
    float currentVolume; // Track volume for display
    bool inOptionsMenu;  // Track if we're in the options sub-menu

    // References to sounds for volume control
    Music* lvlMus;
    Sound* jumpSound;
    Sound* spikeSound;
    Sound* coinSound;
    Sound* flySound;
    Sound* dashSound;
    Sound* breakWallSound;

public:
    Menu(float width, float height, Music* music, Sound* jump, Sound* spike, Sound* coin, Sound* fly, Sound* dash, Sound* breakWall);
    void draw(RenderWindow& window);
    void moveUp();
    void moveDown();
    int getSelectedItemIndex() const;
    void setSoundEffectsState(bool state);
    void setMusicState(bool state);
    void increaseVolume();
    bool isInOptionsMenu() const { return inOptionsMenu; }
    void enterOptionsMenu();
    void exitOptionsMenu();
};
Menu::Menu(float width, float height, Music* music, Sound* jump, Sound* spike, Sound* coin, Sound* fly, Sound* dash, Sound* breakWall)
    : selectedItemIndex(0), MAX_MAIN_ITEMS(4), MAX_OPTIONS_ITEMS(4), soundEffectsOn(true), musicOn(true), currentVolume(50.0f), inOptionsMenu(false) {
    if (!font.loadFromFile("Data/t.ttf")) {
        cerr << "Error: Failed to load font Data/t.ttf\n";
    }
    if (!bgTexture.loadFromFile("Data/bg.png")) {
        cerr << "Error: Failed to load background Data/bg.png\n";
    }
    if (!optionsBgTexture.loadFromFile("Data/options_bg.png")) {
        cerr << "Error: Failed to load options background Data/options_bg.png\n";
    }

    // Set up main menu background
    bgSprite.setTexture(bgTexture);
    float scaleX = static_cast<float>(screen_x) / bgTexture.getSize().x;
    float scaleY = static_cast<float>(screen_y) / bgTexture.getSize().y;
    bgSprite.setScale(scaleX, scaleY);

    // Set up options sub-menu background
    optionsBgSprite.setTexture(optionsBgTexture);
    scaleX = static_cast<float>(screen_x) / optionsBgTexture.getSize().x;
    scaleY = static_cast<float>(screen_y) / optionsBgTexture.getSize().y;
    optionsBgSprite.setScale(scaleX, scaleY);

    // Initialize sound references
    lvlMus = music;
    jumpSound = jump;
    spikeSound = spike;
    coinSound = coin;
    flySound = fly;
    dashSound = dash;
    breakWallSound = breakWall;

    // Main menu items
    const char* mainLabels[4] = {
        "New Game",
        "Options",
        "LeaderBoard",
        "Exit"
    };

    for (int i = 0; i < MAX_MAIN_ITEMS; ++i) {
        mainMenuItems[i].setFont(font);
        mainMenuItems[i].setCharacterSize(30);
        mainMenuItems[i].setString(mainLabels[i]);
        mainMenuItems[i].setFillColor(i == 0 ? Color::Yellow : Color::White);
        if (i != 2) // Adjust position for all items except LeaderBoard
            mainMenuItems[i].setPosition(width / 1.85 - 100, height / 1.55 + i * 60);
        else // LeaderBoard has a slight offset
            mainMenuItems[i].setPosition(width / 1.95 - 100, height / 1.55 + i * 60);
    }

    // Options sub-menu items
    const char* optionsLabels[4] = {
        "Music: ON",
        "Sound Effect: ON",
        "Volume: 50", // Initial value, will be updated dynamically
        "Back"
    };

    for (int i = 0; i < MAX_OPTIONS_ITEMS; ++i) {
        optionsMenuItems[i].setFont(font);
        optionsMenuItems[i].setCharacterSize(30);
        optionsMenuItems[i].setString(optionsLabels[i]);
        optionsMenuItems[i].setFillColor(i == 0 ? Color::Yellow : Color::White);
        optionsMenuItems[i].setPosition(width / 1.85 - 100, height / 1.55 + i * 60);
    }
}

void Menu::draw(RenderWindow& window) {
    if (inOptionsMenu) {
        // Update volume display dynamically
        optionsMenuItems[2].setString("Volume: " + to_string(static_cast<int>(currentVolume)));
        window.draw(optionsBgSprite); // Draw options background
        for (int i = 0; i < MAX_OPTIONS_ITEMS; ++i) {
            window.draw(optionsMenuItems[i]);
        }
    }
    else {
        window.draw(bgSprite); // Draw main menu background
        for (int i = 0; i < MAX_MAIN_ITEMS; ++i) {
            window.draw(mainMenuItems[i]);
        }
    }
}

void Menu::moveUp() {
    if (inOptionsMenu) {
        if (selectedItemIndex > 0) {
            optionsMenuItems[selectedItemIndex].setFillColor(Color::White);
            selectedItemIndex--;
            optionsMenuItems[selectedItemIndex].setFillColor(Color::Yellow);
        }
    }
    else {
        if (selectedItemIndex > 0) {
            mainMenuItems[selectedItemIndex].setFillColor(Color::White);
            selectedItemIndex--;
            mainMenuItems[selectedItemIndex].setFillColor(Color::Yellow);
        }
    }
}

void Menu::moveDown() {
    if (inOptionsMenu) {
        if (selectedItemIndex < MAX_OPTIONS_ITEMS - 1) {
            optionsMenuItems[selectedItemIndex].setFillColor(Color::White);
            selectedItemIndex++;
            optionsMenuItems[selectedItemIndex].setFillColor(Color::Yellow);
        }
    }
    else {
        if (selectedItemIndex < MAX_MAIN_ITEMS - 1) {
            mainMenuItems[selectedItemIndex].setFillColor(Color::White);
            selectedItemIndex++;
            mainMenuItems[selectedItemIndex].setFillColor(Color::Yellow);
        }
    }
}

int Menu::getSelectedItemIndex() const {
    return selectedItemIndex;
}

void Menu::setSoundEffectsState(bool state) {
    soundEffectsOn = state;
    optionsMenuItems[1].setString(soundEffectsOn ? "Sound Effect: ON" : "Sound Effect: OFF");
}

void Menu::setMusicState(bool state) {
    musicOn = state;
    optionsMenuItems[0].setString(musicOn ? "Music: ON" : "Music: OFF");
}

void Menu::increaseVolume() {
    currentVolume += 10.0f;
    if (currentVolume > 100.0f) {
        currentVolume = 0.0f;
    }
    lvlMus->setVolume(currentVolume);
    jumpSound->setVolume(soundEffectsOn ? currentVolume : 0);
    spikeSound->setVolume(soundEffectsOn ? currentVolume : 0);
    coinSound->setVolume(soundEffectsOn ? currentVolume : 0);
    flySound->setVolume(soundEffectsOn ? currentVolume : 0);
    dashSound->setVolume(soundEffectsOn ? currentVolume : 0);
    breakWallSound->setVolume(soundEffectsOn ? currentVolume : 0);
}

void Menu::enterOptionsMenu() {
    inOptionsMenu = true;
    selectedItemIndex = 0; // Reset selection to the first item in the sub-menu
    for (int i = 0; i < MAX_OPTIONS_ITEMS; ++i) {
        optionsMenuItems[i].setFillColor(i == 0 ? Color::Yellow : Color::White);
    }
}

void Menu::exitOptionsMenu() {
    inOptionsMenu = false;
    selectedItemIndex = 1; // Return to "Options" in the main menu
    for (int i = 0; i < MAX_MAIN_ITEMS; ++i) {
        mainMenuItems[i].setFillColor(i == selectedItemIndex ? Color::Yellow : Color::White);
    }
}