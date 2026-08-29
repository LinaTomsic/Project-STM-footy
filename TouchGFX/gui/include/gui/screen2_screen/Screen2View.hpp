#ifndef SCREEN2VIEW_HPP
#define SCREEN2VIEW_HPP

#include <gui_generated/screen2_screen/Screen2ViewBase.hpp>
#include <gui/screen2_screen/Screen2Presenter.hpp>
class Screen2View : public Screen2ViewBase
{
public:
    Screen2View();
    virtual ~Screen2View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();
    virtual void handleClickEvent(const touchgfx::ClickEvent& event);
    virtual void shootBall();
    void resetScores();

protected:
    // premikanje
    bool isShooting;
    bool goalieMoving;

    float ballVelocityX;
    float ballVelocityY;
    int goalieVelocityX;

    // zacetek
    int startX, startY;
    int goalieStartX, goalieStartY;

    // kle dam kako je na zacetku pred pomanjsevanjem
    float ballWidth;
    float ballHeight;

    int scoreGoli;
    int scoreObrambe;

    // text
    static const uint16_t TEXTGOLI_SIZE = 10;
    touchgfx::Unicode::UnicodeChar textGoliBuffer[TEXTGOLI_SIZE];

    static const uint16_t TEXTOBRAMBE_SIZE = 10;
    touchgfx::Unicode::UnicodeChar textObrambeBuffer[TEXTOBRAMBE_SIZE];


    static const int BALL_SIZES = 10; // st velikosti
    int ballSizes[BALL_SIZES]; // arr velikosti
    int ballSizeIndex; // ixVelikosti
    int tickCounter; // skaliranje (koliko se manjsa)

protected:
    static const uint16_t GAMERESULT_SIZE = 20;
    touchgfx::Unicode::UnicodeChar gameResultBuffer[GAMERESULT_SIZE];
};

#endif // SCREEN2VIEW_HPP
