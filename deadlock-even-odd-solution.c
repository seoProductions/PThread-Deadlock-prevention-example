// SOLUTION if the ID of philisopher is even, 
// via semaphores

#include<stdio.h>
#include<semaphore.h>
#include<pthread.h>
#define N 5 //the number of philosophers
sem_t S[N]; //semaphores for chopsticks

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
        if (ph_num % 2 == 0) //is even?
        {
                sem_wait(&S[ph_num]); //take the left chopstick
                printf("Philosopher %d takes chopstick %d \n",ph_num, ph_num);
                sem_wait (&S[(ph_num+1)%N]); //take the right chopstick
                printf("Philosopher %d takes chopstick %d \n",ph_num,(ph_num+1)%N);
        }
        else
        {
                sem_wait (&S[(ph_num+1)%N]); //take the right chopstick
                printf("Philosopher %d takes chopstick %d \n",ph_num, (ph_num+1)%N);
                sem_wait (&S[ph_num]); //take the left chopstick
                printf("Philosopher %d takes chopstick %d \n",ph_num,ph_num);
        }
        printf("Philosopher %d is eating\n",ph_num);
        sleep(1);
}

void put_chopsticks(int ph_num)
{
        printf("Philosopher %d is Hungry\n",ph_num);
        if (ph_num % 2 == 0) //is even?
        {
                sem_post(&S[ph_num]); //take the left chopstick
                printf("Philosopher %d putting chopstick %d \n",ph_num, ph_num);
                sem_post(&S[(ph_num+1)%N]); //take the right chopstick
                printf("Philosopher %d putting chopstick %d \n",ph_num,(ph_num+1)%N);
        }
        else
        {
                sem_post(&S[(ph_num+1)%N]); //take the right chopstick
                printf("Philosopher %d putting chopstick %d \n",ph_num, (ph_num+1)%N);
                sem_post(&S[ph_num]); //take the left chopstick
                printf("Philosopher %d putting chopstick %d \n",ph_num,ph_num);

        }
        printf("Philosopher %d is done eating\n",ph_num);
        sleep(1);
}
