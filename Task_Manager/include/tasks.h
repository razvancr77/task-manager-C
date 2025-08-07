#ifndef TASKS_H
#define TASKS_H

typedef enum
  {
    MICA,//0
    MEDIE,//1
    MARE//2
  }PRIORITY;

typedef enum
  {
    NU,//0
    DA//1
  }STATE;

typedef enum
  {
    ianuarie=1,//1
    februarie,//2
    martie,//3
    aprilie,//4
    mai,//5
    iunie,//6
    iulie,//7
    august,//8
    septembrie,//9
    octombrie,//10
    noiembrie,//11
    decembrie//12
  }MONTH;

typedef struct
{
  int an;
  int zi;
  MONTH luna;
}DATA;

typedef struct
{
  char titlu[50];
  char descriere[256];
  DATA deadline;
  int id;
  STATE expirat;
  PRIORITY prioritate;
  STATE finalizat;
}TASK;


void add_task(TASK **v,int *n,int *capacitate,DATA today);
void delete(TASK *v,int *n,int Id);
void modifica_task(TASK *v,int n,int Id,DATA today);
void clean_tasks(TASK *v,int *n);
void sterge_tot(TASK *v,int *n);
int  zi_max(int an,int luna);

#endif
