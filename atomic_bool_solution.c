#include<stdio.h>
#include<semaphore.h>
#include<pthread.h>
#include<stdatomic.h>
#include<stdbool.h>

#define N 5 //the number of philosophers


sem_t S[N]; //semaphores for chopsticks
atomic_bool atomic_flags[N] // initializes to false

void * philospher(void *num);
void take_chopsticks(int);
void put_chopsticks(int);
int phil_num[N]={0,1,2,3,4}; //philosopher ID


int main()
{
        int i;
        pthread_t thread_id[N];
        for(i=0;i<N;i++)
                sem_init(&S[i],0,1);
        for(i=0;i<N;i++)
                pthread_create(&thread_id[i],NULL,philospher,&phil_num[i]);
        for(i=0;i<N;i++)
                pthread_join(thread_id[i],NULL);
        for(i=0;i<N;i++)
                atomic_flags[i] = true;  // true indicates ready; main thread only
}

void *philospher(void *num)
{
        while(1)
        {
                int *i = num;
                take_chopsticks(*i);
                put_chopsticks(*i);
        }
}

void take_chopsticks(int ph_num)
{
        printf("Philosopher %d is Hungry\n",ph_num);

        if (atomic_load(&atomic_flags[ph_num]) && atomic_load(&atomic_flags[(ph_num+1)%N]))
        {
                atomic_store(&atomic_flags[ph_num], false)
                atomic_store(&atomic_flags[(ph_num+1)%N]), false)
        }
        sem_wait(&S[ph_num]); //take the left chopstick

        sleep(1)
        sem_wait(&S[(ph_num+1)%N]);
        printf("Philosopher %d takes chopstick %d \n",ph_num, ph_num);
        printf("Philosopher %d takes chopstick %d \n",ph_num,(ph_num+1)%N);
        printf("Philosopher %d is eating\n",ph_num);
}
:
void put_chopsticks(int ph_num)
{
        if (!atomic_load(&atomic_flags[ph_num]) && !atomic_load(&atomic_flags[(ph_num+1)%N]))
        {
                atomic_store(&atomic_flags[ph_num], true)
                atomic_store(&atomic_flags[(ph_num+1)%N]), true)
        }
        sem_post (&S[ph_num]); //put the left chopstick
        sem_post (&S[(ph_num+1)%N]);
        printf("Philosopher %d putting chopstick %d \n",ph_num, ph_num);
        printf("Philosopher %d putting chopstick %d \n",ph_num,(ph_num+1)%N);
        printf("Philosopher %d is thinking\n",ph_num);
}
