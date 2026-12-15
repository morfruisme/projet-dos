/*
 * Prod.h
 *
 *  Created on: 6 oct. 2008
 *      Author: Jean-Marc Menaud
 */

#ifndef PROD_H_
#define PROD_H_

#include <sextant/Activity/Threads.h>
#include <sextant/Synchronisation/Semaphore/Semaphore.h>


class Prod : public Threads {
int n;
char *prodConsArray;
Semaphore *sema;
Screen *screen;

public:
	Prod(Semaphore *sem,char *tab,Screen *ec);
	void run();
};
#endif /* PROD_H_ */
