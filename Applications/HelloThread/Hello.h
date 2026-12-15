/*
 * Hello.h
 *
 *  Created on: 1 oct. 2008
 *      Author: Jean-Marc Menaud
 */

#ifndef HELLO_H_
#define HELLO_H_

#include <sextant/Activity/Threads.h>
#include <sextant/Synchronisation/Semaphore/Semaphore.h>

class Hello : public Threads  {
	Screen *e;
	int myNum;
	Semaphore *sem1;
	Semaphore *sem2;
	char *str;

public :
	/**
	 * @brief horloge comptant d'après les interruptions générerées par l'horloge.
	 * @param e écran pour l'affichage
	 * @param c permet d'utiliser le clavier pour arrêter l'horloge.
	 */
//	Hello(){};
//	~Hello();
	void init();
	Hello(Screen *,int);
	Hello(Screen *,int,Semaphore *);
	Hello(Screen *,int,Semaphore *,Semaphore *);
	Hello(Screen *,int,Semaphore *,Semaphore *,char *);

	void run();

};
#endif /* HELLO_H_ */
