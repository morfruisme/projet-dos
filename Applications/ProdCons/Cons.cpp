/*
 * Cons.cpp
 *
 *  Created on: 6 oct. 2008
 *      Author: Jean-Marc Menaud
 */
#include "Cons.h"

Cons::Cons(Semaphore *sem,char *tab,Screen *ec){
	sema=sem;
	prodConsArray=tab;
	screen=ec;
};
void Cons::run(){
	int i=0;
	char c;
	// sema->P();
	while (true) {
		sema->P();
		c=prodConsArray[i++];
		screen->printChar(10,(i-1),WHITE,BLACK,c);
	}
};
