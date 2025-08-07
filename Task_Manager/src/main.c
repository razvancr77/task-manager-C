#include<stdio.h>
#include<stdlib.h>
#include "secondary.h"
#include "file.h"
#include "config.h"
#include<time.h>




int main(void)
{
  //obtinem data curenta;
  DATA today;
  time_t now = time(NULL);              // Obține timpul actual (epoch)
  struct tm *t = localtime(&now);       // Transformă în dată calendaristică locală

  today.zi = t->tm_mday;                  // Ziua lunii (1-31)
  today.luna = t->tm_mon + 1;             // Luna (0-11) → +1 pentru a avea 1-12
  today.an = t->tm_year + 1900;           // Anul (de la 1900) 

  TASK *v=NULL;
  int n=0,capacitate=0,op;
  printf("Doriti sa continuati cu datele anterioare salvate in fisier? (0=nu/1=da):");
  scanf("%d",&op);
  getchar();
  int rez;
  if(op == 1)
    {
      if((rez=load_from_file(&v,&n,&capacitate,"data/tasks.bin")) < 1)
	{
	  if(rez == -1)
	    printf("Nu exista date vechi de incarcat din fisier");
	  else
	    if(rez == 0)
	      {
		printf("Date citite invalide in fisier\nNu mai exista niciun task\n");
		sterge_tot(v,&n);;
	      }
	}
      actualizare_exp(v,n,today);
      printf("\nOptiune executata : AFISARE DATE INCARCATE DIN FISIER\n");
      afisare(v,n,today);
      scrie_txt(v,n,today);
    }
  
  while(1)
    {
      int exit=0;
      printf("\nMENIU:\n 1.Adaugare\n 2.Eliminare\n 3.Afisare\n");
      printf(" 4.Modifica task\n 5.Sortare dupa prioritate\n 6.Sortare dupa deadline\n");
      printf(" 7.Afisare taskuri expirate\n 8.Stergere totala\n 9.Exit\n");
      printf("Scrie operatia : ");
      scanf("%d",&op);
      getchar();
      if(op < 1 || op > 9)
	{
	  printf("Optiune invalida\n");
	  continue;
	}
      
      printf("\nListare id:\n");listare_id(v,n);
      switch(op)
	{
	case 1:
	  {
	    printf("\nOptiune executata : ADAUGARE\n");
	    add_task(&v,&n,&capacitate,today);
	    break;
	  }
	case 2:
	  {
	    printf("Optiune executata : ELIMINARE\n");
	    printf("ID de eliminat : ");
	    int nr;
	    scanf("%d",&nr);
	    getchar();
	    delete(v,&n,nr);
	    break;
	  }
	case 3:
	  {
	    printf("\nOptiune executata : AFISARE\n");
	    afisare(v,n,today);
	    break;
	  }
	case 9:
	  {
	    printf("\nOptiune executata : IESIRE DIN PROGRAM\n");
	    exit=1;
	    break;
	  }
       	case 4:
	  {
	    printf("\nOptiune executata : MODIFICARE\n");
	    printf("ID de modificat : ");
	    int nr;
	    scanf("%d",&nr);
	    getchar();
	    modifica_task(v,n,nr,today);
	    break;
	  }
	case 5:
	  {
	    printf("\nOptiune executata : SORTARE PE PRIORITATE\n");
	    sort_by_priority(v,n);
	    break;
	  }
	case 6:
	  {
	    printf("\nOptiune executata : SORTARE PE DEADLINE\n");
	    sort_by_deadline(v,n);
	    break;
	  }
	case 7:
	  {
	    printf("\nOptiune executata : AFISARE TASKURI EXPIRATE\n");
	    afisare_expirate(v,n,today);
	    break;
	  }
	case 8:
	  {
	    printf("\nOptiune executata : STERGE TOATE TASKURILE\n");
	    sterge_tot(v,&n);
	    break;
	  }
	}
      if(exit == 1)
	break;
      scrie_txt(v,n,today);
    }

  printf("Toate sarcinile care au fost finalizate se vor sterge din evidenta\n");
  clean_tasks(v,&n);
  if(save_to_file(v,n,"data/tasks.bin") < 1)
    fprintf(stderr,"NU s-au putut salva datele in fisier\n");
  free(v);
  return 0;
}
