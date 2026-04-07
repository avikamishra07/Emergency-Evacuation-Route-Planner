#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

int graph[MAX][MAX];
int n;

void bfs(int start, int end, int order[], int *orderLen, int path[], int *pathLen){
    int visited[MAX]={0};
    int parent[MAX];
    int queue[MAX];
    int front=0,rear=0;

    for(int i=0;i<n;i++) parent[i]=-1;

    queue[rear++]=start;
    visited[start]=1;

    while(front<rear){
        int u=queue[front++];
        order[(*orderLen)++] = u;

        if(u==end) break;

        for(int v=0; v<n; v++){
            if(graph[u][v] && !visited[v]){
                visited[v]=1;
                parent[v]=u;
                queue[rear++]=v;
            }
        }
    }

    int cur=end;
    int temp[MAX], len=0;
    while(cur!=-1){
        temp[len++]=cur;
        cur=parent[cur];
    }

    for(int i=len-1;i>=0;i--)
        path[(*pathLen)++] = temp[i];
}

void dfs(int start, int end, int order[], int *orderLen, int path[], int *pathLen){
    int visited[MAX]={0};
    int parent[MAX];
    int stack[MAX];
    int top=-1;

    for(int i=0;i<n;i++) parent[i]=-1;

    stack[++top]=start;

    while(top!=-1){
        int u=stack[top--];

        if(!visited[u]){
            visited[u]=1;
            order[(*orderLen)++] = u;

            if(u==end) break;

            for(int v=n-1; v>=0; v--){
                if(graph[u][v] && !visited[v]){
                    parent[v]=u;
                    stack[++top]=v;
                }
            }
        }
    }

    int cur=end;
    int temp[MAX], len=0;
    while(cur!=-1){
        temp[len++]=cur;
        cur=parent[cur];
    }

    for(int i=len-1;i>=0;i--)
        path[(*pathLen)++] = temp[i];
}

int main(int argc, char *argv[]) {

    if(argc < 4) return 1;

    int start = atoi(argv[1]);
    int end   = atoi(argv[2]);

    char *matrix = argv[3];

    n = 1;
    for(int i=0; matrix[i]; i++)
        if(matrix[i] == ',')
            n++;

    int idx=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            graph[i][j] = matrix[idx++] - '0';
        }
        idx++; // skip comma
    }

    int bfsOrder[MAX], bfsPath[MAX], dfsOrder[MAX], dfsPath[MAX];
    int bfsOrderLen=0, bfsPathLen=0, dfsOrderLen=0, dfsPathLen=0;

    bfs(start,end,bfsOrder,&bfsOrderLen,bfsPath,&bfsPathLen);
    dfs(start,end,dfsOrder,&dfsOrderLen,dfsPath,&dfsPathLen);

    printf("{");

    printf("\"bfs\":{\"order\":[");
    for(int i=0;i<bfsOrderLen;i++){
        printf("%d",bfsOrder[i]);
        if(i<bfsOrderLen-1) printf(",");
    }
    printf("],\"path\":[");
    for(int i=0;i<bfsPathLen;i++){
        printf("%d",bfsPath[i]);
        if(i<bfsPathLen-1) printf(",");
    }
    printf("]},");

    printf("\"dfs\":{\"order\":[");
    for(int i=0;i<dfsOrderLen;i++){
        printf("%d",dfsOrder[i]);
        if(i<dfsOrderLen-1) printf(",");
    }
    printf("],\"path\":[");
    for(int i=0;i<dfsPathLen;i++){
        printf("%d",dfsPath[i]);
        if(i<dfsPathLen-1) printf(",");
    }
    printf("]}}");

    return 0;
}