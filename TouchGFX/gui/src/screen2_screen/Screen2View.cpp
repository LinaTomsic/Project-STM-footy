#include <gui/screen2_screen/Screen2View.hpp>
#include <stdlib.h>
#include "cmsis_os.h"

extern osSemaphoreId_t semShootHandle;

Screen2View::Screen2View() :
    isShooting(false),
    goalieMoving(false),
    scoreGoli(0),
    scoreObrambe(0)
{
}

void Screen2View::setupScreen()
{
    Screen2ViewBase::setupScreen();

    // zacetni polozaji po koordinatah x, y
    startX = ball.getX();
    startY = ball.getY();
    goalieStartX = vratar.getX();
    goalieStartY = vratar.getY();

    //stevce na 0
    scoreGoli = 0;
    scoreObrambe = 0;

    //povezem kodo z zapisi na zaslonu
    textGoli.setWildcard(textGoliBuffer);
    textObrambe.setWildcard(textObrambeBuffer);

    //zacetni prikaz 0
    Unicode::snprintf(textGoliBuffer, TEXTGOLI_SIZE, "%d", scoreGoli);
    Unicode::snprintf(textObrambeBuffer, TEXTOBRAMBE_SIZE, "%d", scoreObrambe);

    textGoli.invalidate();
    textObrambe.invalidate();

    //da se bo zoga manjsala
    for (int i = 0; i < BALL_SIZES; i++)
    {
        ballSizes[i] = 80 - (i * 6);
    }

    //gameResultText.setWildcard1(gameResultBuffer);
    //gameResultText.setVisible(false);
    //gameResultText.invalidate();
}

void Screen2View::handleTickEvent()
{
	if (osSemaphoreAcquire(semShootHandle, 0) == osOK)
	    {
	        shootBall(); // Sproži strel
	   }
    if (isShooting)
    {
        ball.moveRelative((int)ballVelocityX, (int)ballVelocityY);

        tickCounter++;
        if (tickCounter % 3 == 0 && ballSizeIndex < BALL_SIZES - 1)
        {
            ball.invalidate();
            ballSizeIndex++;
            int newSize = ballSizes[ballSizeIndex];
            ball.setWidthHeight(newSize, newSize);
            ball.invalidate();
        }

        if (goalieMoving)
        {
            int jumpY = (ball.getY() < 140) ? -1 : 0;
            vratar.moveRelative(goalieVelocityX, jumpY);
        }

        ball.invalidate();
        vratar.invalidate();

        if (ball.getY() < 65)
        {
            isShooting = false;
            goalieMoving = false;
            tickCounter = 0;

            // Logika za zadetek/obrambo znotraj okvira gola (140-340)
            if (ball.getX() > 140 && ball.getX() < 340)
            {
                if (ball.getRect().intersect(vratar.getRect()))
                {
                    scoreObrambe++;
                    Unicode::snprintf(textObrambeBuffer, TEXTOBRAMBE_SIZE, "%d", scoreObrambe);
                    textObrambe.invalidate();
                }
                else
                {
                    scoreGoli++;
                    Unicode::snprintf(textGoliBuffer, TEXTGOLI_SIZE, "%d", scoreGoli);
                    textGoli.invalidate();
                }
            }


                //ponastavi žogo za naslednji strel
                ballSizeIndex = 0;
                ball.setWidthHeight(80, 80);
                ball.setXY(startX, startY);
                vratar.setXY(goalieStartX, goalieStartY);
                ball.invalidate();
                vratar.invalidate();

        }
    }
}


void Screen2View::handleClickEvent(const ClickEvent& event)
{
    if (event.getType() == ClickEvent::RELEASED && !isShooting && !gameResultText.isVisible())
    {
        int clickX = event.getX();
        ballVelocityX = (float)(clickX - ball.getX()) / 30.0f;
        ballVelocityY = -3.5f;
        isShooting = true;
        ballSizeIndex = 0;
        goalieVelocityX = ((rand() % 3) - 1) * 4;
        goalieMoving = true;
    }
    Screen2ViewBase::handleClickEvent(event);
}

void Screen2View::resetScores()
{
    //ponastavi
    scoreGoli = 0;
    scoreObrambe = 0;

    // posodobi
    Unicode::snprintf(textGoliBuffer, TEXTGOLI_SIZE, "%d", scoreGoli);
    Unicode::snprintf(textObrambeBuffer, TEXTOBRAMBE_SIZE, "%d", scoreObrambe);


    //textGoli.invalidate();
    //textObrambe.invalidate();


    gameResultText.setVisible(false);
    gameResultText.invalidate();

    ball.setVisible(true);
    ball.setXY(startX, startY);
    ball.setWidthHeight(80, 80); // Prvotna velikost
    ball.invalidate();

    vratar.setXY(goalieStartX, goalieStartY);
    vratar.invalidate();

    // Ustavi  streljanje
    isShooting = false;
    goalieMoving = false;
}

void Screen2View::tearDownScreen()
{
    Screen2ViewBase::tearDownScreen();
}

void Screen2View::shootBall()
{
    if (!isShooting)
    {
        // nakljucno X znotraj okvira gola (med 140 in 340)
        int targetX = 140 + (rand() % 200);

        // Izračunamo smer glede na položaj žoge
        ballVelocityX = (float)(targetX - ball.getX()) / 30.0f;
        ballVelocityY = -3.5f;
        isShooting = true;
        ballSizeIndex = 0;
        goalieVelocityX = ((rand() % 3) - 1) * 4;
        goalieMoving = true;
    }
}
