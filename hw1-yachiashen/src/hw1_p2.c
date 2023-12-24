#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 15000

int main(int argc, const char * argv[]) {
    int test_case, n, ops;
    scanf("%d", &test_case);
    char operation[10]={};
    
    int x, y;
    int height[MAX], parent[MAX];
    for(int i=0 ; i<test_case ;i++){
        
        scanf("%d %d", &n, &ops);
        for(int k=0 ; k<n ; k++){
            height[k]=1;
            parent[k]=k;
        }
        
        for(int j=0 ; j<ops ;j++){
            scanf("%s", operation);
            if(strcmp(operation,"union")==0){
                scanf("%d %d", &x, &y);
                while(parent[x]!=x){
                    x = parent[x];
                }
                while(parent[y]!=y){
                    y = parent[y];
                }
                
                if(x==y){
                    continue;
                }
                else if(height[x]>=height[y]){
                    parent[y] = x;
                    if(height[x]==height[y]){
                        height[x]++;
                    }
                }
                else{
                    parent[x] = y;
                }
            }
            else if(strcmp(operation,"same")==0){
                scanf("%d %d", &x, &y);
                while(parent[x]!=x){
                    x = parent[x];
                }
                while(parent[y]!=y){
                    y = parent[y];
                }
                if(x==y)
                    printf("true\n");
                else
                    printf("false\n");
            }
            else{
                scanf("%d", &x);
                while(parent[x]!=x){
                    x = parent[x];
                }
                printf("%d\n",x);
            }
                
        }
        
        
        
        
    }
    
    return 0;
}

