#include<stdio.h>
#include<stdlib.h>
#include "tasks.h"

int save_to_file(TASK *v,int n,const char *path)// < 1 caz de eroare
{
  FILE *f=fopen(path,"wb");
  if(f==NULL)
    {
      fprintf(stderr,"'save_to_file': nu s-a deschis fisierul\n");
      return -1;
    }
  int nr=fwrite(&n,sizeof(int),1,f);
  if(nr != 1)
    {
      fclose(f);
      return 0;
    }
  int write=fwrite(v,sizeof(TASK),n,f);
  fclose(f);
  if(write != n)
    return 0;
  return 1;
}


int load_from_file(TASK **v,int *n,int *capacitate,const char *path)
{
  FILE *f=fopen(path,"rb");
  if(f==NULL)
    {
      fprintf(stderr,"'load_from_file': nu s-a deschis fisierul(NU EXISTA)\n");
      return -1;
    }
  int r=fread(n,sizeof(int),1,f);
  if(r != 1 || *n < 0)
    {
      fclose(f);
      return 0;
    }
  *capacitate=*n;

  *v=NULL;
  (*v)=malloc(sizeof(TASK) * (*capacitate));
  if(!(*v))
    {
      fprintf(stderr,"'load_from_file': alocare dinamica vector\n");
      fclose(f);
      return 0;
    }
  
  int read=fread(*v,sizeof(TASK),*n,f);
  fclose(f);
  if(read != *n)
    {
      free(*v);
      return 0;
    }
  
  return 1;
}
