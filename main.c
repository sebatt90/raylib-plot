#include "raylib.h"
#include "math.h"

// derivative function
const double eps = 0.003;
double difference(double (*f)(double), double x){
  return (f(x+eps)-f(x))/eps;
}

// globals
static Vector2 start_pos = {20, 500};
static int steps = 10;
static float dist=30.0f;
static float size=10.0f;

double quad(double x) {
  return pow(x,2);
}

double linear(double x){
  return x;
}

int main(void){
  InitWindow(1280,720, "derivatives");

  while(!WindowShouldClose()){
    // Input
    dist += (IsKeyDown(KEY_E)-IsKeyDown(KEY_Q))*100.0f*GetFrameTime();
    size += (IsKeyDown(KEY_C)-IsKeyDown(KEY_Z))*100.0f*GetFrameTime();

    start_pos.x += (IsKeyDown(KEY_A)-IsKeyDown(KEY_D))*1000.0f*GetFrameTime();
    start_pos.y += (IsKeyDown(KEY_W)-IsKeyDown(KEY_S))*1000.0f*GetFrameTime();

    BeginDrawing();
    ClearBackground(WHITE);

    // draw func
    double (*func)(double) = linear; // replace 'linear' with other function to see the difference

    float prev=0;
    for(double i=0;i<=steps;i+=0.1){
      //draw func
      DrawLine(start_pos.x+prev,start_pos.y-(func(i-0.1)*size),start_pos.x+prev+dist,start_pos.y-(func(i)*size),BLACK);
      // draw derivative
      DrawLine(start_pos.x+prev,start_pos.y-(difference(func,i-0.1)*size),start_pos.x+prev+dist,start_pos.y-(difference(func,i)*size),GREEN);
      prev += dist;
    }

    EndDrawing();
  }
}
