/*
Exercise 03: Time to Sleep (usleep & Gettimeofday)
Dosya: ex03/timer.c

Amaç: Zaman yönetimi ve usleep fonksiyonunun hassasiyetini anlamak.

Görev:

gettimeofday kullanarak o anki zamanı milisaniye cinsinden alan bir fonksiyon yaz.

Bir thread başlat. Bu thread:

Başlangıç zamanını kaydetsin.

200ms boyunca usleep ile uyusun.

Uyandıktan sonra geçen süreyi hesaplayıp yazdırsın.

Not: usleep(200000) tam olarak 200ms sürmeyebilir, aradaki farkı gözlemle (Philo projesindeki is_dead kontrolü için bu çok kritiktir).
*/

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
	
long get_time_in_ms()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
}

void *sleep_and_measure(void *arg)
{
	long start_time = get_time_in_ms();
	usleep(200000); // 200 ms
	long end_time = get_time_in_ms();
	printf("Geçen süre: %ld ms\n", end_time - start_time);
	return NULL;
}

int main(int ac, char **av)
{
	pthread_t thread;

	pthread_create(&thread, NULL, sleep_and_measure, NULL);
	pthread_join(thread, NULL);
	return 0;
}
