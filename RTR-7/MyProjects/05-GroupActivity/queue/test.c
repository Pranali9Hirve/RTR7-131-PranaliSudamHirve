#include<stdio.h>

int queue[5];
int front = -1;
int rear = -1;

int main()
{
    // Function declaration
    void enqueue(int);
    void dequeue(void);
    void display(void);

    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);
    enqueue(50);
    display();
    dequeue();
    printf("After dequeue\n");
    display();
    return 0;
}

void enqueue(int value)
{
    if (rear == 4)
    {
        printf("full!! \n");
    }
    else
    {
        if (front == -1)
        {
            front = 0;
        }
        rear++;
        queue[rear] = value;
    }
}

void dequeue()
{
    if (front == -1 || rear == -1)
    {
        printf("Empty!! \n");
    }
    else
    {
        printf("Removed element is %d \n = ", queue[front]);
        front++;
        if (front > rear)
        {
            front = -1;
            rear = -1;
        }
    }
}

void display()
{
    for (int i = front; i<= rear; i++)
    {
        printf("%d\n", queue[i]);
    }
}
