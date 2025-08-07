#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include "tasks.h"
#include "secondary.h"

int generate_id(TASK *v,int n)
{
  int max=-1;
  for(int i=0;i<n;i++)
    if(max < v[i].id)
      max=v[i].id;
  return max+1;
}

int bisect(int an)
{
  return (an % 4 == 0 && (an % 100 != 0 || an % 400 == 0));
}

int zi_max(int an,int luna)
{
  int bis=bisect(an);
  int val_max=0;
  if(luna == ianuarie || luna == martie || luna == mai || luna == iulie || luna == august || luna == octombrie || luna == decembrie)
    val_max = 31;
  else
    val_max=30;
  if(luna == februarie)
    {
      if(bis)
	val_max=29;
      else
	val_max=28;
    }
  return val_max;
}

void complete_deadline(TASK *nou)
{
  printf("DEADLINE(YYYY-MM-DD) :\n");
  unsigned int auxi;
  while(1)
    {
      printf("An : ");
      int da=scanf("%u",&auxi);
      getchar();
      if(da == 1 && auxi >= 0 && auxi <= 4096)
	break;
      printf("Anul nu e corespunzator!\n");
    }
  
  nou->deadline.an = auxi;
  while(1)
    {
      printf("Luna : ");
      int da=scanf("%u",&auxi);
      getchar();
      if(da == 1 && auxi >= ianuarie && auxi <= decembrie)
	break;
      //else
      printf("Luna nu e corespunzatoare!\n");
    }
  nou->deadline.luna = auxi;

  while(1)
    {
      printf("Ziua : ");
      int da=scanf("%u",&auxi);
      getchar();
      int val_max=zi_max(nou->deadline.an,nou->deadline.luna);
      if(da == 1 && auxi > 0 && auxi <= val_max)
	break;
      printf("Ziua nu e corespunzatoare!\n");
    }
   nou->deadline.zi = auxi;
   printf("\n"); 
  
}





void add_task(TASK **v,int *n,int *capacitate,DATA today)
{
  //REALOCARE MEMORIE
  if(*n + 1 >= *capacitate)//e deja full 
    {
      if(*capacitate==0)
	*capacitate=1;
      else
	(*capacitate)*=2;
      
      TASK *temp;
      temp=realloc(*v,(*capacitate)*sizeof(TASK));
      if(temp==NULL)
	{
	  free(*v);
	  fprintf(stderr,"Realocare pe elem %d esuata\n",*n);
	  exit(1);
	}
      *v=temp;
    }


 
  TASK *nou=&(*v)[*n];

  //completare titlu
  printf("TITLU : ");
  fgets(nou->titlu,50,stdin);
  int m=strlen(nou->titlu);
  if(nou->titlu[m-1] == '\n')
    nou->titlu[m-1]='\0';

  //completare descriere
  printf("DESCRIERE : ");
  fgets(nou->descriere,256,stdin);
  m=strlen(nou->descriere);
  if(nou->descriere[m-1] == '\n')
    nou->descriere[m-1]='\0';

  //completare deadline
  while(1)
    {
      complete_deadline(nou);
      if(expired(nou,today) == NU)
	break;
      printf("Deadline-ul trebuie sa fie in viitor\n");
    }
  //completare expirat
  nou->expirat=NU;

  
  //completare id
  nou->id=generate_id(*v,*n);

  //completare prioritate
  printf("PRIORITATE(0,1,2 = mica,medie,mare) : ");
  int aux;
  while(1)
    {
      scanf("%d",&aux);
      if(aux == 0 || aux == 1 || aux == 2)
	break;
      printf("Prioritatea trebuie sa fie intre [0,2] : ");
    }
  getchar();
  nou->prioritate=aux;

  
  //completare finalizat
  nou->finalizat=0;

  
  (*n)++;

}


TASK *search_task(TASK *v,int n,int Id)
{
  for(int i=0;i<n;i++)
    if(v[i].id == Id)
      return &v[i];
  return NULL;
}

void delete(TASK *v,int *n,int Id)
{
  TASK *task=search_task(v,*n,Id);
  if(task == NULL)
    return;
  int j = task - v;
  for(int i=j;i<*n-1;i++)
    v[i]=v[i+1];
  (*n)--;
}

void sterge_tot(TASK *v,int *n)
{
  for(int i=0;i<*n;i++)
    {
      delete(v,n,v[i].id);
      i--;
    }
}

void modifica_task(TASK *v,int n,int Id,DATA today)
{
  TASK *task=search_task(v,n,Id);
  if(task == NULL)
    {
      printf("Nu s-a gasit taskul\n");
      return;
    }
  int alegere;
  //modifica titlu
  printf("Titlu curent: %s\nDoriti schimbarea titlului? (0=nu,1=da) : ",task->titlu);
  scanf("%d",&alegere);
  getchar();
  if(alegere == 1)
    {
      printf("Titlul modificat : ");
      fgets(task->titlu,50,stdin);
      if(task->titlu[strlen(task->titlu)-1] == '\n')
	task->titlu[strlen(task->titlu)-1] = '\0';
    }

  
  //modifica descriere
  printf("Descriere curenta : %s\nDoriti schimbarea descrierii? (0=nu,1=da) : ",task->descriere);
  scanf("%d",&alegere);
  getchar();
  if(alegere == 1)
    {
      printf("Descriere modificata : ");
      fgets(task->descriere,256,stdin);
      if(task->descriere[strlen(task->descriere)-1] == '\n')
	task->descriere[strlen(task->descriere)-1] = '\0';
    }


  //modificare deadline
  printf("Deadline curent : %04u-%02u-%02u\nDoriti schimbarea deadlineului? (0=nu,1=da) : ",task->deadline.an,task->deadline.luna,task->deadline.zi);
  scanf("%d",&alegere);
  getchar();
  if(alegere == 1)
    {
      printf("Deadline modificat : ");
      while(1)
	{
	  complete_deadline(task);
	  //completare expirat
	  if(expired(task,today) == NU)
	    break;
	  printf("Deadline-ul trebuie sa fie in viitor\n");
	}
      
      task->expirat=NU;
    }

  
  //modificare prioritate
  printf("Prioritate curenta: %d\nDoriti schimbarea prioritatii? (0=nu,1=da) : ",task->prioritate);
  scanf("%d",&alegere);
  getchar();
  if(alegere == 1)
    {
      printf("Prioritate modificata : ");
      int aux;
      while(1)
	{
	  scanf("%d",&aux);
	  if(aux == 0 || aux == 1 || aux == 2)
	    break;
	  printf("Prioritatea trebuie sa fie intre [0,2] : ");
	}
      getchar();
      task->prioritate=aux;
    }

  //modificare finalizat
  printf("Stadiu finalizare curent :  %s\nDoriti schimbarea stadiului de finalizare? (0=nu,1=da) : ",task->finalizat ? "DA" : "NU");
  scanf("%d",&alegere);
  getchar();
  if(alegere == 1)
    {
      task->finalizat=!(task->finalizat);
      printf("Finalizat modificat : %s\n", task->finalizat ? "DA" : "NU");
    }
}

void clean_tasks(TASK *v,int *n)
{
  for(int i=0;i<*n;i++)
    if(v[i].finalizat == DA)
      {
	delete(v,n,v[i].id);
	i--;
      }
}

