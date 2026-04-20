/*
Exercise 01: The Race Condition (Yarış Durumu)
Dosya: ex01/race_condition.c

Amaç: Birden fazla thread aynı değişkene müdahale ettiğinde ne olduğunu gözlemlemek.

Görev:

Global bir tam sayı değişkeni tanımla: int counter = 0;

2 adet thread oluştur. Her iki thread de bir döngü içinde bu değişkeni 1.000.000 kez artırsın (counter++).

Thread'ler bittikten sonra main içinde counter değerini ekrana yazdır.

Gözlem: Sonucun neden tam olarak 2.000.000 çıkmadığını anlamaya çalış (Data Race).
*/

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#define NUM_INCREMENTS 1000000

int counter = 0;
int main(int ac, char **av)
{
	pthread_t thread1, thread2;
	void *increment_counter(void *arg)
	{
		int i = 0;
		while (i < NUM_INCREMENTS)
		{
			counter++;
			i++;
		}
		return NULL;
	}
	pthread_create(&thread1, NULL, increment_counter, NULL);
	pthread_create(&thread2, NULL, increment_counter, NULL);
	pthread_join(thread1, NULL);
	pthread_join(thread2, NULL);
	printf("Final counter değeri: %d\n", counter);
	return 0;
}
