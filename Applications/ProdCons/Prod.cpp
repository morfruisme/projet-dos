/*
 * Prod.cpp
 *
 *  Created on: 6 oct. 2008
 *      Author: Jean-Marc Menaud
 */

#include "Prod.h"

Prod::Prod(Semaphore *sem,char *tab,Screen *ec){
	sema=sem;
	prodConsArray=tab;
	screen=ec;
};

void Prod::run(){
	int n=0;
	for (int i=0;i<70;i++) {
		prodConsArray[i]='$';
		screen->printChar(9,i,WHITE,BLACK,prodConsArray[i]);
		sema->V();
	}
};
