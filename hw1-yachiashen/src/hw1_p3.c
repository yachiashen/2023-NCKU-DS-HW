#include <stdio.h>
#include <stdlib.h>

int cmp(const void *A, const void *B){
    return (*(int **)A)[2] - (*(int **)B)[2];
}
int find(int n, int parent[]){
    if(parent[n]!= n){
        return find(parent[n], parent);
    }
    return n;
}
int main(int argc, const char * argv[]){
    int V, E;
    scanf("%d %d", &V, &E);
    
    int *parent = (int *)malloc(sizeof(int)*(V+1));
    for(int i=0; i<V ;i++){
        parent[i]=i;
    }
    
    int **x = (int **)malloc(sizeof(int *)*(E+1));

    for(int i=0 ; i<E ; i++){
        x[i] = (int *)malloc(sizeof(int)*3);
        scanf("%d %d %d", &x[i][0], &x[i][1], &x[i][2]);
    }
    qsort(x, E, sizeof(int *), cmp);
    long long int total = 0;
    int count = 0;
    for(int i=0 ; i<E ; i++){
        if(count == V-1)
            break;
        int n1 = x[i][0], n2 = x[i][1], w = x[i][2];
        n1 = find(n1, parent);
        n2 = find(n2, parent);
        if(n1 == n2)
            continue;
        else{
            parent[n1] = n2;
            total += w;
            count++;
        }
    }
    printf("%lld", total);
    return 0;
}

