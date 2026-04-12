#pragma once
#include <SFML/Audio.hpp>
#include <iostream>
#include <string>
using namespace sf;
using namespace std;

class SoundManager {
public:
    SoundBuffer jumpBuffer;
    SoundBuffer spikeBuffer;
    SoundBuffer coinBuffer;
    SoundBuffer flyBuffer;
    SoundBuffer dashBuffer;
    SoundBuffer breakWallBuffer;

    Sound jumpSound;
    Sound spikeSound;
    Sound coinSound;
    Sound flySound;
    Sound dashSound;
    Sound breakWallSound;

    Music lvlMus;

    static bool soundEffectsOn;
    static bool musicOn;
    static float currentVolume;

    bool jumpSoundLoaded;
    bool spikeSoundLoaded;
    bool coinSoundLoaded;
    bool flySoundLoaded;
    bool dashSoundLoaded;
    bool breakWallSoundLoaded;
    bool musicLoaded;

public:

    SoundManager() : jumpSoundLoaded(false), spikeSoundLoaded(false), coinSoundLoaded(false),
        flySoundLoaded(false), dashSoundLoaded(false), breakWallSoundLoaded(false), musicLoaded(false) {
        jumpSoundLoaded = jumpBuffer.loadFromFile("Data/jump.wav");
        if (!jumpSoundLoaded) {
            cerr << "Error: Failed to load jump.wav\n";
        }
        else {
            jumpSound.setBuffer(jumpBuffer);
        }

        spikeSoundLoaded = spikeBuffer.loadFromFile("Data/spike.wav");
        if (!spikeSoundLoaded) {
            cerr << "Error: Failed to load spike.wav\n";
        }
        else {
            spikeSound.setBuffer(spikeBuffer);
        }

        coinSoundLoaded = coinBuffer.loadFromFile("Data/coin.wav");
        if (!coinSoundLoaded) {
            cerr << "Error: Failed to load coin.wav\n";
        }
        else {
            coinSound.setBuffer(coinBuffer);
        }

        flySoundLoaded = flyBuffer.loadFromFile("Data/fly.wav");
        if (!flySoundLoaded) {
            cerr << "Error: Failed to load fly.wav\n";
        }
        else {
            flySound.setBuffer(flyBuffer);
        }

        dashSoundLoaded = dashBuffer.loadFromFile("Data/dash.wav");
        if (!dashSoundLoaded) {
            cerr << "Error: Failed to load dash.wav\n";
        }
        else {
            dashSound.setBuffer(dashBuffer);
        }

        breakWallSoundLoaded = breakWallBuffer.loadFromFile("Data/break_wall.wav");
        if (!breakWallSoundLoaded) {
            cerr << "Error: Failed to load break_wall.wav\n";
        }
        else {
            breakWallSound.setBuffer(breakWallBuffer);
        }
        musicLoaded = lvlMus.openFromFile("Data/labrynth.wav");
        if (!musicLoaded) {
            cerr << "Error: Failed to load labrynth.wav\n";
        }
        else {
            lvlMus.setVolume(currentVolume);
            lvlMus.setLoop(true);
            lvlMus.play();
        }

        jumpSound.setVolume(soundEffectsOn ? currentVolume : 0);
        spikeSound.setVolume(soundEffectsOn ? currentVolume : 0);
        coinSound.setVolume(soundEffectsOn ? currentVolume : 0);
        flySound.setVolume(soundEffectsOn ? currentVolume : 0);
        dashSound.setVolume(soundEffectsOn ? currentVolume : 0);
        breakWallSound.setVolume(soundEffectsOn ? currentVolume : 0);
    }

    ~SoundManager() = default;

    void playJumpSound() {
        if (soundEffectsOn && jumpSoundLoaded) {
            jumpSound.play();
        }
    }

    void playSpikeSound() {
        if (soundEffectsOn && spikeSoundLoaded) {
            spikeSound.play();
        }
    }

    void playCoinSound() {
        if (soundEffectsOn && coinSoundLoaded) {
            coinSound.play();
        }
    }

    void playFlySound() {
        if (soundEffectsOn && flySoundLoaded) {
            flySound.play();
        }
    }

    void playDashSound() {
        if (soundEffectsOn && dashSoundLoaded) {
            dashSound.play();
        }
    }

    void playBreakWallSound() {
        if (soundEffectsOn && breakWallSoundLoaded) {
            breakWallSound.play();
        }
    }

    void playMusic() {
        if (musicLoaded && musicOn && lvlMus.getStatus() != Music::Playing) {
            lvlMus.play();
        }
    }

    void pauseMusic() {
        if (musicLoaded && lvlMus.getStatus() == Music::Playing) {
            lvlMus.pause();
        }
    }

    static bool isSoundEffectsOn() { return soundEffectsOn; }
    static bool isMusicOn() { return musicOn; }
    static void setSoundEffectsState(bool state) {
        soundEffectsOn = state;
    }

    static void setMusicState(bool state) {
        musicOn = state;
    }

    static float getVolume() { return currentVolume; }
    static void increaseVolume() {
        currentVolume += 10.0f;
        if (currentVolume > 100.0f) {
            currentVolume = 0.0f;
        }
    }

    void applyVolumeAndState() {
        lvlMus.setVolume(currentVolume);
        jumpSound.setVolume(soundEffectsOn ? currentVolume : 0);
        spikeSound.setVolume(soundEffectsOn ? currentVolume : 0);
        coinSound.setVolume(soundEffectsOn ? currentVolume : 0);
        flySound.setVolume(soundEffectsOn ? currentVolume : 0);
        dashSound.setVolume(soundEffectsOn ? currentVolume : 0);
        breakWallSound.setVolume(soundEffectsOn ? currentVolume : 0);

        if (musicOn) {
            playMusic();
        }
        else {
            pauseMusic();
        }
    }
};

// Define static members outside the class
bool SoundManager::soundEffectsOn = true;
bool SoundManager::musicOn = true;
float SoundManager::currentVolume = 50.0f;
