//This lovely question! It has the easiest implementation ever!
//Idea: missing_count = ValueAT(index) - (index+1)
// We can use binary search to find the first index where missing_count >= K

#include <stdio.h>
#include <stdlib.h>

int main(){
    int N, K;
    scanf("%d %d", &N, &K);

    int *arr = (int *)malloc(N * sizeof(int));

    for(int i=0; i<N; i++)
        scanf("%d", &arr[i]);

    int low =0;
    int high = N-1;

    //Binary search
    while(low<=high){
        int mid = low + (high-low)/2;

        int missing_count = arr[mid] - (mid+1);

        if(missing_count<K){
            //Not enough missing numbers so Kth ele is to the right
            low = mid+1;
        }
        else{
            //We have enough missing numbers so Kth ele is to the left or it can be mid itself
            high = mid-1;
        }
    }

    printf("\n%d\n", low+K); 
    // low is the first index where missing_count >= K, so low+K gives Kth missing number

    return 0;
}