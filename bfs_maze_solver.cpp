#include<stdio.h>
#define MAX 20

int queue[MAX];
int f = -1;
int r = -1;

int adj_matrix[10][10];
int n;

int adjMatrixInput()
{
	
	printf("\nEnter the Values for Adjacency Matrix:\n");
	printf("  ");
	for(int i=0;i<n;i++)
		printf("%d ",i);
		printf("\n");
	for(int i=0;i<n;i++)
	{
		printf("%d ",i);
		for(int j=0;j<n;j++)
		{
			scanf("%d",&adj_matrix[i][j]);
		}
	}
}

void enqueue(int ch)
{
	if(r == MAX)
		printf("Queue Full..\n");
	else
	{
		if(f == -1 && r == -1)
		f = r = 0;
		else if(f == 0 && r == 0)
			r = 1;
		else
			r++;
			
		queue[r] = ch;
	}
}

int dequeue()
{
	int del = -1;
	
	if(f == -1)
		printf("Queue Empty..\n");
	else if(f == 0 && r == 0)
	{
		del = queue[f];
		f = r = -1;
	}
	else if(f == r)
	{
		del = queue[f];
		f = r = -1;
	}
	else
	{
		del = queue[f];
		f++;
	}
	
	return del;
}

bool isEmpty()
{
	if(f == -1 && r == -1)
		return true;
	else
		return false;
}

void bfs()
{
	int src;
	int visited[n];
	int parent[n];
	int last;
	
	for(int i=0;i<n;i++)
	{
		visited[i] = 0;
		parent[i] = i;
	}
	
	printf("Enter the Source Node and Destination : ");
	scanf("%d%d",&src,&last);
	
	if(src>=n)
		printf("Not a Node..\n");
	else
	{
		enqueue(src);
		visited[src] = 1;
		
		while(!isEmpty())
		{
			int item = dequeue();
			printf("%d->",item);
			
			for(int i=0;i<n;i++)
			{
				if(adj_matrix[item][i] == 1 && visited[i] == 0)
				{
					enqueue(i);
					visited[i] = 1;	
					parent[i] = item;
				}
			}
		}
		
		
		printf("\n\nPATH TO PARENT:");
		int i = last;
		printf("%d <- ",i);
		while(parent[i] != i)
		{
			printf("%d <- ",parent[i]);
			i = parent[i];
		}
	}
}

main()
{
		
	printf("Enter the Number of Nodes : ");
	scanf("%d",&n);
	
	
	adjMatrixInput();
	bfs();
}