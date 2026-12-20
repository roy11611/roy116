#include <stdio.h>
int bmiLevel(int height, int weight);
//파라미터: height: 신장(cm), weight: 체중(kg)
//수행내용: 비만도 계산 후 비만등급을 판정한다.
//리턴값: 비만등급 (0~4): 0 (Underweight), 1 (Normal weight), 2 (Overweight), 3 (Mild obesity), 4 (Severe obesity)


int main() {
  int height, weight; // 신장(cm), 체중(kg)
  char bmi_string[5][20] = {"Underweight","Normal weight","Overweight","Mild obesity","Severe obesity"};
  scanf("%d %d", &height, &weight);
  bmiLevel(height, weight);

   return 0;
}
int bmiLevel(int height, int weight){
  float bmi;
  bmi = (float)weight / ((float)height / 100.0f) / ((float)height / 100.0f);
  if(bmi < 18.5){
    printf("Underweight (0)");
  }
  else if(bmi >= 18.5 && bmi < 23){
    printf("Normal weight (1)");
  }
  else if(bmi >= 23 && bmi < 25){
    printf("Overweight (2)");
  }
   else if(bmi >= 25 && bmi < 30){
    printf("Mild obesity (3)");
  }
   else if(bmi >= 30){
    printf("Severe obesity (4)");
  }
  return bmi;
}