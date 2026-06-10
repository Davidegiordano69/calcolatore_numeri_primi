//Numeri Primi Coppie 
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


void genera (int k) ; // stampa i numeri primi;
int partition(int array[], int basso, int alto); // Sottofunzione del quicksort
void quicksort(int array[], int basso, int alto) ; //quick sort
int genera_m1(int **m1, int n, int g) ;// -- restituisce i numeri scritti nel triangolo superiore
int genera_m2(int **m1,int n, int g); // ++ 
void genera_m3(int **m1,int n, int g); // + -  
int in_vect(int **m, int vect [],int n, int l) ; // inserisce il triangolo superiore della matrice in un vettore
int * in_one(int v1[], int v2[], int v3[],int a,int c,int b,int  *m); // inserisce i 3 vettori in uno unico 
int left_shift(int v[], int k, int n);// n = new size of v[]; 
int binary(int a[], int x, int j); // return -1 if K not in v; return j (indice di k in v);
int rim_dup (int v1[], int v2[], int n, int m); // return n = new size of v1
int ** all_mat(int n); //alloca le matrici
void deall(int ** m, int n); //dealloca le matrici
void pmat(int **m, int n); //stampa una matrice
void pvet(int v[], int n); // stampa un vettore
int dup (int v[], int n);
int main ()
{
	int r=0;
	int k=1;
	int n, **m1, ** m2, **m3;
	int h,a;
	printf(" \n Inserisci il numero limite per la ricerca coppie : ");
	scanf("%d", &h);
//	printf("inserisci il lato della matrice ");
//	scanf("%d", &n);

//	printf("%d\n",h);
	n = log (h)* sqrt(h*2);   
//	printf("%d\n",n);
	
	m1 = all_mat(n); // allocazione matrici 
	m2 = all_mat(n);	
	m3 = all_mat(n);	
	


	int *v1, *v2, *v3, *v;
	
	int t;
	printf(" \n ");
	int y; // y numero di elementi validi della matrice m1 e di m2
	y =	genera_m1(m1, n, h);//creazione matrice dei k non validi secondo la regola S1
//	printf("%d\n",y);
//	pmat (m1,n);
	a = genera_m2(m2, n,h);	 	//creazione matrice dei k non validi secondo la regola S2
//	printf("%d\n",a);
//	pmat(m2,n);
//	printf ("M3 \n");
	genera_m3(m3, n, h); 	//creazione matrice dei k non validi secondo la regola S3	
//	pmat(m3,n);
	
	int c = n*n; //Numero di elementi da considerare della matrice m3
//	printf("\n %d %d %d",y,a,c);
	v1 = malloc (y * sizeof(int)); 	// allocazione vettore degli elementi della matrice m1
	v2 = malloc (a * sizeof(int)); // allocazione vettore degli elementi della matrice m2
	v3 = malloc (c * sizeof(int));	// allocazione vettore degli elementi della matrice m3
	
	int	m = 0; // taglia del vettore unico 
	if ( v1 == NULL || v2 == NULL || v3 == NULL)
	{
		printf ("Allocazione fallita");
		exit (1);
	}
//	printf ("%d", a);
	y = in_vect(m1, v1, y, n); // spostamento degli elementi di m1 nel vettore 
 	a = in_vect(m2, v2, a, n); // spostamento degli elementi di m2 nel vettore 
	c = in_vect(m3, v3, c, n); // spostamento degli elementi di m3 nel vettore 
//	pvet (v1, y);
//	pvet (v2, a);
//	pvet (v3, c);
	

	
	deall (m1, n); // dealloca la matrice m1

	
	deall (m2, n); // dealloca la matrice m2
	

	deall (m3, n); // dealloca la matrice m3
	

	quicksort(v1, 0, y-1); // ordinamento del vettore della regola S1

	quicksort(v2, 0, a-1); // ordinamento del vettore della regola s2

	quicksort(v3, 0, c-1); // ordinamento del vettore della regola s3

	v = in_one(v1,v2,v3, y,c,a, &m); // Rimozione di ogni duplicato e inserimento in modo ordinato dei 3 vettori nel vettore unico 
//	pvet(v,m);
//	printf ("%d", m);

//	printf("free1");
	free (v1); //deallocazione dei singoli vettori 
//	printf("free2");
	free (v2);
//	printf("free3");
	free (v3);

	int o, g = 1;

	printf ("\n 3 5\n");
	while (r<m && (6*k)+1 < h) // indica quando fermare la generazione di numeri 
	{	
		o = binary (v, k, m); // o diventa la posizione del numero 
		if ( o == -1)
		{	
			genera(k); // genera 6k +1 e 6k-1, stampandoli a schermo
	
			g++; //contatore che indica quante coppie di primi gemelli sono state trovate
		}
		else 
			r++; //contatore che permette di fermarci se non siamo pi  sicuri di generare numeri primi
		k++; //incremento indice di generazione 
	}
	printf ("  \n \n risultato : %d ", g); // stampa quantit  di coppie di numeri primi gemelli trovati 
}

// Funzione per eseguire il partitioning e trovare il pivot
int partition(int array[], int basso, int alto)
{
   	int pivot = array[alto];
    	int i = (basso - 1);
	int j;
    for ( j = basso; j <= alto - 1; j++) {
        if (array[j] < pivot) {
            i++;
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }
    int temp = array[i + 1];
    array[i + 1] = array[alto];
    array[alto] = temp;
    return (i + 1);
}

// Funzione principale per eseguire l'ordinamento quick sort
void quicksort(int array[], int basso, int alto) 
{
    if (basso < alto) {
        int pivot = partition(array, basso, alto);

        quicksort(array, basso, pivot - 1);
        quicksort(array, pivot + 1, alto);
    }
}

int genera_m1(int ** m, int n, int g) // -- 
{
	int i, j, f;
	for (i = 1; i<= n; i++)
	{
		for (j = 1; j <= n; j++)
		{
			
			if ( i<= j && (5 *((6* i*j) - (i) - (j))) < g )
			{	
				m[i-1][j-1] = (6* i*j) - (i) - (j);
				f++;
			}
			else 
				m[i-1][j-1] = 0;
		}
	}
	return f;
}
int genera_m2(int ** m, int n, int g) // ++
{
	int i, j,c=0;
	for (i = 1; i<= n; i++)
	{
		for (j = 1; j <= n; j++)
		{	
		//	m[i-1][j-1] = 0;
			if ( i<= j && (5 *((6* i*j) + (i) + (j))) < g  )
//
			{
				m[i-1][j-1] = (6* i*j) + i + j;
				c++;
			}
			else 
				m[i-1][j-1] = 0;
		}
	}
	return c;
}
void genera_m3(int ** m, int n, int g) // + -
{
	int i, j, c = 0;
	
	for (i = 1; i <= n; i++)
	{
		for (j = 1; j <= n; j++)
		{	
			if ((5 *((6* i*j) - (i) - (j))) <= g)
			{	
//				printf(" \n \n valore corretto");
				m[i-1][j-1] = (6* i*j) + i - j ;
				c++;
			}
			else 
				m[i-1][j-1] = 0; 
		}
	}
	
}

int in_vect(int **m, int vect [],int n, int l) //inserisce il triangolo superiore nel vettore
{
	int i, j , k=0;
	//printf(" stampa in in_vect \n\n");
	for (i = 0; i < l; i++)
	{
		for (j = 0; j< l; j++)
		{
			if ( m[i][j] == 0)
			    continue;
			
		//    printf ("%d %d %d \n ",m[i][j], i, j);
			vect[k] = m[i][j];
			k++;
			if (i == l && j == l)
				break;
		}
	}
	return k;
//	printf ("\n\n");

}

int * in_one(int v1[], int v2[], int v3[],int a,int c,int b,int  *m)
{
//	printf (" \n Inizio in one \n ");
	// ricerca binaria di v1 su v2, se lo si trova si elimina da v1, restituisce la nuova size di v1;
	//stesso procedimento per v2 su v3;
	// stesso procedimento per v3 su v1;
	//si confronta l'elemento di ogni vettore per capire quale mettere prima 
	
	
	
//	printf("====================> %ld \n", (long) t);	

		
//	printf("%d %d %d \n", a, b, c);
	a = dup (v1, a); //rimozione dei duplicati all'interno del vettore stesso 
	b = dup (v2, b); //rimozione dei duplicati all'interno del vettore stesso 
	c = dup (v3, c); //rimozione dei duplicati all'interno del vettore stesso 
	
	b = rim_dup (v1,v2, a, b); // rimozione degli elementi di v2 in comune con v1
	c = rim_dup (v2,v3, b, c); // rimozione degli elementi di v3 in comune con v2
	a = rim_dup (v3, v1, c, a); //rimozione degli elementi di v1 in comune con v3

//	pvet(v1,a);
//	pvet(v2,b);
//	pvet(v3,c);	
	
	

	*m = a+b+c; // taglia vettore unico
	int * p; // dichiarazione vettore unico 
	p = malloc (sizeof(int) *(a+b+c)); //allocazione vettore unico 
	
	
	if (p== NULL)
		printf ("Malloc Fallita");
	
	int i;
	int  f, h, j; // dichiarazione indici per ogni vettore 
	f=h=j= 0; // inzializzazione a 0 di f per v1, h per v2, j per v3
	for (i = 0; i < *m; i ++)  // combinazione dei singoli vettori all'interno di uno unico 
	{		
	       if (f < a && (h==b || v1[f] < v2[h]) && (j==c || v1[f] < v3[j]))
	        {
	            p[i] = v1[f];
	            f++;
	        }
	        else if (h < b && (j==c || v2[h] < v3[j]))
	        {
	            p[i] = v2[h];
	            h++;
	        }
	        else if (j < c)
	        {
	            p[i] = v3[j];
	            j++;
	        }
	        else if (f < a) 
			{
	            p[i] = v1[f];
	            f++;
	        } 
	        else if (h < b) 
			{
	            p[i] = v2[h];
	            h++;
	        }
	        else 
			{
	            p[i] = v3[j];
	            j++;
	        }
	    }
    return p;
}
int left_shift(int v[], int k, int n) // n = new size of v[]; 
{
	int i = 0;
	for (i = k; i < n-1; i ++)
	{
		v[i] = v[i+1];
	}
	return n-1;
	
}

int binary(int a[], int x, int j) // return -1 if K not in v; return j (indice di k in v);
{
	int i = 0, pos = -1;
	 // j = numero di elementi, per essere indice j-- ;
	int m;
	  // Ciclo di ricerca binaria
    do {
        m = (i + j) / 2; // Calcolo dell'indice medio

        if (a[m] == x) { // Se il numero   stato trovato
            pos = m; // Memorizza la posizione del numero
        } else if (a[m] < x) { // Se il numero nella posizione media   minore di x, cerca nella met  superiore
            i = m + 1;
        } else { // Se il numero nella posizione media   maggiore di x, cerca nella met  inferiore
            j = m - 1;
        }
    } while (i <= j && pos == -1); // Continua finch  gli indici non si sovrappongono o il numero   stato trovato
	return pos;
}
int rim_dup (int v1[], int v2[], int n, int m) // return n = new size of v1
{
	int i, j= -1;
	for (i = 0; i < n; i++)
	{	
		j = binary(v2, v1[i], m);
	//	printf("pos : %d \n", j);
		if (j >= 0)
		{
			//printf ("key %d in pos: %d \n ", v1[i], j);
			m = left_shift(v2,j, m);
		
		}
		j= 0;		
	}
//	printf("\n \n n: %d", n);
	return m;
}

void genera (int k) 
{ 
	int x, y;
	
	x = (6*k) + 1;
	y = (6*k) - 1;
	printf ("%d %d : %d \n", y,x, k);
	

}


int ** all_mat(int n)  
{	int i;
	int ** m1= (int **) malloc (sizeof (int *)* n);
	if  (m1 == NULL)
		exit (1);
	for (i=0; i < n; i++)
	{
		m1[i] = (int*) malloc (sizeof(int) * n);
		if (m1[i] == NULL )
			exit (1);
	}
	return m1;
}
void deall(int ** m, int n)
{
	int i;
	for (i = 0; i < n; i++)
	{
		free (m[i]);
	}
	free (m);

}
void pmat (int **m, int n)
{
	int r,w;
	for (r = 0; r < n; r++)
	{
		for (w = 0; w <n; w++)
		{
		printf ("%d \t", m[r][w]);
		}
		printf ("\n");
	}
	printf ("\n \n \n \n ");
	
}
void pvet(int v[], int n)
{
	int i;
	for (i = 0; i < n; i++)
		printf ("%d \n", v[i]);
	printf ("\n \n \n ");

}
int dup (int v[], int n)
{
	int i = 0;
	while (i < n)
	{
		if (v[i] == v[i+1])
			n = left_shift (v, i, n);
		i++;
	}
	return n;
}
