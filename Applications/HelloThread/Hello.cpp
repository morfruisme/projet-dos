/*
 * Hello.cpp
 *
 *  Created on: 1 oct. 2008
 *      Author: Jean-Marc Menaud
 */
#include "Hello.h"

void Hello::init(){
}

 Hello::Hello(Screen* ecr,int i){
	e=ecr;
	myNum=i;
}

 Hello::Hello(Screen* ecr,int i,Semaphore *sm1,Semaphore *sm2,char *digits){
 	e=ecr;
 	myNum=i;
 	sem1=sm1;
 	sem2=sm2;
 	str=digits;
 }

void Hello::run(){

	sem1->P();
	for ( ; *str != '\n' ; str++)
	    {
			sem2->P();
			e->printChar(WHITE,BLACK,*str);
			sem2->V();
	}

}
