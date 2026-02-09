#include <stdio.h>
#include <stdlib.h>

struct proces {
    int pid;
    int arrivalTime;
    int burstTime;
    int completionTime;
    int turnaroundTime;
    int waitinTime;
    struct proces* next;
}

struct proces* creatnode(int pid,int arrivaltime,int bursttime) {
    struct proces* newnode=(struct proces*)malloc(sizeof(struct proces));
    newnode->pid=pid;
    newnode->arrivalTime=arrivaltime;
    newnode->burstTime=bursttime;
    newnode->completionTime=0;
    newnode->turnaroundTime=0;
    newnode->waitinTime=0;
    newnode->next=NULL;
return newnode;

}

void insertProcess(struct proces **head,int pid,int arrivaltime,int bursttime) {
    struct proces* newprocess=creatnode(pid,arrivaltime,bursttime);
    

            if(head==NULL){
                head=newprocess;
            }
                struct proces* temp=head;
                 while(temp->next!=NULL){
                    temp=temp-next;
                 }
            temp->next=newprocess;     


}

void calculateFCFS(struct Process* head) {
    int currentTime = 0;
    struct Process* temp = head;

    while (temp != NULL) {
        if (currentTime < temp->arrivalTime)
            currentTime = temp->arrivalTime;

        temp->completionTime = currentTime + temp->burstTime;
        temp->turnaroundTime = temp->completionTime - temp->arrivalTime;
        temp->waitingTime = temp->turnaroundTime - temp->burstTime;
        currentTime = temp->completionTime;

        temp = temp->next;
    }
}       
void display(struct Process* head) {
    printf("PID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n");
    struct Process* temp = head;
    while (temp != NULL) {
        printf("%d\t%d\t%d\t%d\t\t%d\t\t%d\n",
               temp->pid,
               temp->arrivalTime,
               temp->burstTime,
               temp->completionTime,
               temp->turnaroundTime,
               temp->waitingTime);
        temp = temp->next;
    }
}



int main (){
    int n,i,at,bt;
    struct proces * head=NULL;
    printf("\nenter the number of process:");
    scanf("%d",&n);


        for(i=1;i<=n;i++){
        printf("\nenter the burst time and arriaval time");
        scanf("%d %d",&at,&bt)
        insertProcess(&head,i,at,bt);
        }

        calculateFCFS(head);
        
    
        return 0;    
}