/*
 * Hello.cpp
 *
 *  Created on: 1 oct. 2008
 *      Author: Jean-Marc Menaud
 */
#include "InfiniteHello.h"

void InfiniteHello::init(){
//	initias((void *) this,e);
//	e=ecr;
}

InfiniteHello::InfiniteHello(Screen* ecr,int i){
	e=ecr;
	myNum=i;
}

InfiniteHello::InfiniteHello(Screen* ecr,int i,Semaphore *sm1,Semaphore *sm2,char *digits){
 	e=ecr;
 	myNum=i;
 	sem1=sm1;
 	sem2=sm2;
 	str=digits;
 }

void InfiniteHello::run(){
	char *temp;
	temp=str;
	while(1) {
	for ( ; *str != '\n' ; str++)
	    {
			e->printChar(WHITE,BLACK,*str);
	}
	str=temp;
	}
/*	for (int i=0;i<10;i++){
		sem1->P();
		e->printString("Hello");
		e->printNumber(myNum);
		e->printString(" la sem : ");
		e->printNumber(sem1->getValue());
		sem2->V();
	}*/
}
