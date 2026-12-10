void bubble_sort(int a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}
//комментарий
//ещё комментарий

int main(){
    int a[] = {4, 2};
    bubble_sort(a, 3);
    return 0;
}