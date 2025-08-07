#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include "tasks.h"
#include "config.h"

int zile_ramase(DATA task,DATA today)
{
  int year=today.an;
  int month=today.luna;
  int day=today.zi;

  int zile=0;
  int max=0;
  int pas=0;
  
  while(year != task.an || month !=task.luna || day != task.zi)
    {
      max=zi_max(year,month);//zile maxime in luna
      
      if(year == task.an && month == task.luna)//acelasi an si aceeasi luna
	{
	  pas = task.zi - day;
	  day=task.zi;
	}
      else
	{
	  pas = (day == max) ? 1 : (max - day + 1);
	  day=1;
	}
      
      zile+=pas;

      	if(year != task.an || month != task.luna)//daca luna trebuie sa creasca
	  {
	    if(month == decembrie)
	      {
		year++;
		month = ianuarie;
	      }
	    else
	      month++;
	  }
    }
  return zile;
}



void afisare(TASK *v,int n,DATA today)
{
  printf("...................................................");
  for(int i=0;i<n;i++)
    {
      printf("\n%d.\nTITLU : %s\n",i+1,v[i].titlu);
      printf("DESCRIERE : %s\n",v[i].descriere);
      printf("DEADLINE(YY-MM-DD) : %04d-%02d-%02d\n",v[i].deadline.an,v[i].deadline.luna,v[i].deadline.zi);
      
      printf("EXPIRAT : %s\n", v[i].expirat ? "DA" : "NU");
      printf("ID: %d\n",v[i].id);
      int p=v[i].prioritate;
      char prio[6];
      prio[0]='\0';
      switch(p)
	{
	case 0:
	  {
	    strcpy(prio,"MICA");
	    break;
	  }
	case 1:
	  {
	    strcpy(prio,"MEDIE");
	    break;
	  }
	case 2:
	  {
	    strcpy(prio,"MARE");
	    break;
	  }
	}
      printf("PRIORITATE : %s\n",prio);
      printf("FINALIZAT: %s\n", v[i].finalizat ? "DA" : "NU");
      int termen=zile_ramase(v[i].deadline,today);
      if(termen <= LIM && termen >= 0)
	printf("\033[38;5;226mAU MAI RAMAS %d ZILE!\n\033[0m\n",termen);
      if(termen < 0)
	printf("\033[0;31mESTE EXPIRAT!\n\033[0m\n");
      printf("...................................................");
      printf("\n");
    }
  printf("\nNumar de task-uri : %d\n",n);
  if(n==0)
    printf("GOL\n");
  
  
}

void listare_id(TASK *v,int n)
{
  for(int i=0;i<n;i++)
    printf("ID : %d, Titlu : %s\n",v[i].id,v[i].titlu);
  printf("\n");
}




STATE expired(TASK *task,DATA today)
{
  if(task->deadline.an < today.an)
    return DA;
  if(task->deadline.an == today.an)
    {
      if(task->deadline.luna < today.luna)
	return DA;
      if(task->deadline.luna == today.luna)
	{
	  if(task->deadline.zi < today.zi)
	    return DA;
	}
    }
  return NU;
}

int maiMic(const TASK *task,const TASK *today)//1 daca task < today in deadline
{
  if(task->deadline.an < today->deadline.an)
    return 1;
  if(task->deadline.an == today->deadline.an)
    {
      if(task->deadline.luna < today->deadline.luna)
	return 1;
      if(task->deadline.luna == today->deadline.luna)
	{
	  if(task->deadline.zi < today->deadline.zi)
	    return 1;
	  if(task->deadline.zi == today->deadline.zi)
	    return -1;//identic
	}
    }
  return 0;
}


void afisare_expirate(TASK *v,int n,DATA today)
{
  for(int i=0;i<n;i++)
    if(expired(&v[i],today) == DA)
      {
	printf("\n%d.\nTITLU : %s\n",i+1,v[i].titlu);
	printf("DESCRIERE : %s\n",v[i].descriere);
	printf("DEADLINE(YY-MM-DD) : %04u-%02u-%02u\n",v[i].deadline.an,v[i].deadline.luna,v[i].deadline.zi);
	printf("EXPIRAT : %s\n", v[i].expirat ? "DA" : "NU");
	printf("ID: %d\n",v[i].id);
	int p=v[i].prioritate;
	char prio[6];
	prio[0]='\0';
	switch(p)
	  {
	  case 0:
	    {
	      strcpy(prio,"MICA");
	      break;
	    }
	  case 1:
	    {
	      strcpy(prio,"MEDIE");
	      break;
	    }
	  case 2:
	    {
	      strcpy(prio,"MARE");
	      break;
	    }
	  }
	printf("PRIORITATE : %s\n",prio);
	printf("FINALIZAT: %s\n", v[i].finalizat ? "DA" : "NU");
	printf("\n");
      }
  if(n==0)
    printf("GOL\n");
}



int compar_prioritate(const void *a,const void *b)
{
  const TASK *e1=(const TASK *)a;
  const TASK *e2=(const TASK *)b;
  if(e1->prioritate < e2->prioritate)
    return 1;
  if(e1->prioritate > e2->prioritate)
    return -1;
  return 0;
}

int compar_deadline(const void *a,const void *b)
{
  const TASK *e1=(const TASK *)a;
  const TASK *e2=(const TASK *)b;
  if(maiMic(e1,e2) == 1)
    return -1;
  if(maiMic(e1,e2) == 0)
    return 1;
  return 0;
}

void sort_by_priority(TASK *v,int n)
{
  qsort(v,n,sizeof(TASK),compar_prioritate);
}

void sort_by_deadline(TASK *v,int n)
{
  qsort(v,n,sizeof(TASK),compar_deadline);
}


void actualizare_exp(TASK *v,int n,DATA today)
{
  for(int i=0;i<n;i++)
    if(expired(&v[i], today) == DA)
      v[i].expirat=DA;
}



void scrie_txt(TASK *v,int n,DATA today)
{
  FILE *f=fopen("data/tasks.txt","w");
  if(!f)
    {
      fprintf(stderr,"Nu s-a putut deschide fisierul text\n");
      return;
    }

  
  fprintf(f,"...................................................");
  for(int i=0;i<n;i++)
    {
      fprintf(f,"\n%d.\nTITLU : %s\n",i+1,v[i].titlu);
      fprintf(f,"DESCRIERE : %s\n",v[i].descriere);
      fprintf(f,"DEADLINE(YY-MM-DD) : %04d-%02d-%02d\n",v[i].deadline.an,v[i].deadline.luna,v[i].deadline.zi);
      
      fprintf(f,"EXPIRAT : %s\n", v[i].expirat ? "DA" : "NU");
      fprintf(f,"ID: %d\n",v[i].id);
      int p=v[i].prioritate;
      char prio[6];
      prio[0]='\0';
      switch(p)
	{
	case 0:
	  {
	    strcpy(prio,"MICA");
	    break;
	  }
	case 1:
	  {
	    strcpy(prio,"MEDIE");
	    break;
	  }
	case 2:
	  {
	    strcpy(prio,"MARE");
	    break;
	  }
	}
      fprintf(f,"PRIORITATE : %s\n",prio);
      fprintf(f,"FINALIZAT: %s\n", v[i].finalizat ? "DA" : "NU");
      int termen=zile_ramase(v[i].deadline,today);
      if(termen <= LIM && termen >= 0)
	fprintf(f,"AU MAI RAMAS %d ZILE!\n",termen);
      if(termen < 0)
	fprintf(f,"ESTE EXPIRAT!\n");
      fprintf(f,"...................................................");
      fprintf(f,"\n");
    }
  fprintf(f,"\nNumar de task-uri : %d\n",n);
  if(n==0)
    fprintf(f,"GOL\n");
  fclose(f);
}

