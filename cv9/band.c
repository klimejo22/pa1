#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct song{
    char *skupina;
    char *album;
    char *skladba;
    int rok;
};

// "nafukovaci" pole skladeb;
struct pole{
   song *p_songs;
   int n_songs;
   int capacity;
};
// zkusim rozdelit vstupni string na 3 casti + int a nic by mi nemelo zbyt tzn. strlen(str4)==0
// pokud uspech vraci rok skladby
// pokud neuspech vraci 0
int check(char *buff,char *str1,char *str2,char *str3,char *str4)
{
    // navratova hodnota sscanf musi byt 4
    // pokud by byla 5, pak radek obsahuje string(y) navic => je nevalidni
    int j,k;
    j=sscanf(buff,"%d %s %s %s %s",&k,str1,str2,str3,str4);
    if (j==4) return k;
    j=sscanf(buff,"%s %d %s %s %s",str1,&k,str2,str3,str4);
    if (j==4) return k;
    j=sscanf(buff,"%s %s %d %s %s",str1,str2,&k,str3,str4);
    if (j==4) return k;
    j=sscanf(buff,"%s %s %s %d %s",str1,str2,str3,&k,str4);
    if (j==4) return k;

    return 0;
}

// viceklicove razeni
int cmp_song(const void *a, const void *b)
{
  struct song sa=*(struct song *)a;
  struct song sb=*(struct song *)b;

  int ya=sa.rok;
  int yb=sb.rok;
  if (ya!=yb)
    return ya-yb;
  // pokud jsou roky shodne, nasleduje rozhodnuti podle 2. klice (názvu skupiny) pomoci fce strcmp()
  // ...
  return 0;
}

void uprav_string(char *s)
{
  int i,size=strlen(s);
  // nahradim vsechny podtrzitka mezerami
  for(i=0;i<size;i++)
    if (s[i]=='_') s[i]=' ';
  // posuneu ukoncovaci symbol pred zaverecne mezery a tim vlastne string zkratim
  for(i=size-1;i>=0;i--)
    if (s[i]!=' ') break;
  s[i+1]=0;
}


int radek(struct pole *database)
{
    // idea jak nacist a osetrit jeden radek
    char *buff = NULL;
    size_t len=0;
    ssize_t i;
    i=getline(&buff, &len, stdin);
    int j;
    int s1,s2,s3,s4;
    // mam nacteny 1 radek v buff
    // mohu si udelat fci, ktera v buff najde zacatky 3 stringu + 1 intu
    // ja to udelam pomoci fce sscanf
    char *str1=(char *)malloc(i*sizeof(char));
    char *str2=(char *)malloc(i*sizeof(char));
    char *str3=(char *)malloc(i*sizeof(char));
    char *str4=(char *)malloc(i*sizeof(char));
    j=check(buff,str1,str2,str3,str4);
    if ((j<1900)||(j>2100))
    {
      // TODO chybny radek, co dal ?
    }
    s1=strlen(str1);
    s2=strlen(str2);
    s3=strlen(str3);
    s4=strlen(str4);
    uprav_string(str1);
    uprav_string(str2);
    uprav_string(str3);
      // TODO mely by zde byt dalsi testy na hodnotu j,s1,s2,s3,s4
    printf("j=%d %d %d %d %d\n",j,s1,s2,s3,s4);
    printf("j=%d %s %s %s\n",j,str1,str2,str3);
    // TODO chybi "nafukovani" pole
    int index=database->n_songs;
    database->p_songs[index].rok=j;
    // 4 < strlen(skupina) < strlen(album) < strlen(skladba)
    if ((s1<s2)&&(s2<s3))
    {
      database->p_songs[index].skupina=strdup(str1);
      database->p_songs[index].album=strdup(str2);
      database->p_songs[index].skladba=strdup(str3);
    }
    // TODO dalsi moznosti podle s1,s2,s3
    free(str1);
    free(str2);
    free(str3);
    free(str4);
    return 1;
}


int main()
{

  struct pole DB;
  DB.n_songs=1;
  DB.capacity=1;
  DB.p_songs=(song *)malloc(sizeof(song));
  radek(&DB);
  qsort(DB.p_songs, DB.n_songs, sizeof(struct song), cmp_song);
  return 1;
}
