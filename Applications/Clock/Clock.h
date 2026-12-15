#ifndef CLOCK_H
#define CLOCK_H

#include <drivers/Screen.h>
#include <drivers/Keyboard.h>
#include <sextant/types.h>
#include <drivers/timer.h>

/**
 * @file Clock.h
 * @class Clock
 * @brief Une horloge comptant de 0 à 9 lors des interruptions du timer.
 */
class Clock {
	Screen *e;
	Timer *t;
public :
	/**
	 * @brief horloge comptant d'après les interruptions générerées par l'horloge.
	 * @param e écran pour l'affichage
	 * @param c permet d'utiliser le clavier pour arrêter l'horloge.
	 */
	Clock(Screen* e,Timer* t);
	void showTime();

};

#endif
