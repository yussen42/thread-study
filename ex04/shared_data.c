/*
Exercise 04: The Shared Table (Struct Passing)
Dosya: ex04/shared_data.c

Amaç: Thread'lere argüman olarak karmaşık veriler (struct) göndermek.

Görev:

Bir t_data struct'ı oluştur. İçinde bir counter ve o counter'ı koruyan bir mutex olsun.

Main içinde bu struct'ı bir kez oluşturup değerlerini ata.

5 adet thread oluştur ve her birine aynı struct'ın adresini gönder.

Her thread, bu paylaşılan struct içindeki counter'ı güvenli bir şekilde artırsın.

Kural: Global değişken kullanmak yasaktır!
*/

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#define NUM_INCREMENTS 100000

typedef struct s_data
{
	int counter;
	pthread_mutex_t mutex;
}	t_data;

void *increment_counter(void *arg)
{
	t_data *data = (t_data *)arg;
	int i = 0;
	while (i < NUM_INCREMENTS)
	{
		pthread_mutex_lock(&data->mutex);
		data->counter++;
		pthread_mutex_unlock(&data->mutex);
		i++;
	}
	return NULL;
}

int main(int ac, char **av)
{
	pthread_t threads[5];
	t_data data;
	data.counter = 0;
	pthread_mutex_init(&data.mutex, NULL);
	int i = 0;
	while (i < 5)
	{
		pthread_create(&threads[i], NULL, increment_counter, (void *)&data);
		i++;
	}
	i = 0;
	while (i < 5)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	printf("Final counter değeri: %d\n", data.counter);
	pthread_mutex_destroy(&data.mutex);
	return 0;
}

