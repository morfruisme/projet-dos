#include "Clock.h"

/**
 * Variable déclarée dans le fichier tic.cpp servant à compter les tics de l'horloge.
 */

//JMMM R75

Clock::Clock(Screen* ecr,Timer *timer) {
	e=ecr;
	t=timer;
}

void Clock::showTime() {
	int secs=0;
	int minutes=0;
	int temp=0;

	temp=t->getSeconds();

	secs  = temp % 60;

	minutes = temp / 60  ;


	e->printString(0,39,"::",WHITE);

	if (minutes<10) {e->printNumber(0,37,0);e->printNumber(0,38,minutes);}
	else e->printNumber(0,37,minutes);

	if (secs<10) {e->printNumber(0,41,0);e->printNumber(0,42,secs);}
	else e->printNumber(0,41,secs);
}
