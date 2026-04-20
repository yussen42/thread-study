/*
Exercise 00: Hello Thread
Dosya: ex00/hello_thread.c

Amaç: Bir thread oluşturmayı ve onu sonlandırmayı öğrenmek.

Görev:

Ana programında (main) 10 adet thread oluştur.

Her thread, kendi numarasını ekrana basmalı (Örn: "Ben 3 numaralı thread'im").

Ana thread (main), tüm çocuk thread'lerin işini bitirmesini beklemeli ve en son "Tüm işler bitti" yazdırıp kapanmalı.

İpucu: pthread_create ve pthread_join fonksiyonlarını araştır.
*/

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

void *thread_function(void *arg)
{
	int thread_num = *((int *)arg);
	printf("Ben %d numaralı thread'im\n", thread_num);
	return NULL;
}

int main(int ac, char **av)
{
	pthread_t threads[10];
	int i;

	int thread_args[10];
	i = 0;
	while (i < 10)
	{
		thread_args[i] = i;
		pthread_create(&threads[i], NULL, thread_function, (void *)&thread_args[i]);
		i++;
	}
	i = 0;
	while (i < 10)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	printf("Tüm işler bitti\n");
	return 0;
}
