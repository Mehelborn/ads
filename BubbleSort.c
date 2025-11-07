#include <stdio.h>

int BubbleSort(int *(arr)[], int len);

int main() {
  int len = 10;
  int arr[] = {1, 5, 7, 2, 3, 4, 10, 9, 8, 6};

  int result = BubbleSort(&arr, len);
  if (result == 0) {
    printf("success!\n");
  }
  for (int i = 0; i < len; i++) {
    printf("%d, ", arr[i]);
  }

  return 0;
}

int BubbleSort(int *(arr)[], int len) { return -1; }
