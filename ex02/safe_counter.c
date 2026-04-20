/*
Exercise 02: The Protector (Mutex)
Dosya: ex02/safe_counter.c

Amaç: Mutex kullanarak veri yarışlarını (Race Condition) engellemek.

Görev:

Exercise 01'deki aynı programı al.

Bir pthread_mutex_t tanımla ve başlat (init).

Thread'ler counter++ işlemini yapmadan önce mutex'i kilitlesin (lock), işlem bittikten sonra kilidi açsın (unlock).

Sonuç: Şimdi sonucun her zaman 2.000.000 çıktığından emin ol.
*/

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#define NUM_INCREMENTS 1000000
int counter = 0;

int main(int ac, char **av)
{
	
	pthread_t thread1, thread2;
	pthread_mutex_t mutex;
	pthread_mutex_init(&mutex, NULL);
	void *increment_counter(void *arg)
	{
		int i = 0;
		while (i < NUM_INCREMENTS)
		{
			pthread_mutex_lock(&mutex);
			counter++;
			pthread_mutex_unlock(&mutex);
			i++;
		}
		return NULL;
	}
	pthread_create(&thread1, NULL, increment_counter, NULL);
	pthread_create(&thread2, NULL, increment_counter, NULL);
	pthread_join(thread1, NULL);
	pthread_join(thread2, NULL);
	printf("Final counter değeri: %d\n", counter);
	pthread_mutex_destroy(&mutex);
	return 0;
}
