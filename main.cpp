#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>

using namespace std;

Color green={166,200,100,255};
Color darkGreen={44, 51, 30,255};
//750pixel
int cellSize=30;
int cellCount=25;
double lastUpdatetime=0;

bool eventTrigger(double interval){
    double currentTime=GetTime();
    if(currentTime-lastUpdatetime>=interval){
        lastUpdatetime=currentTime;
        return true;
    }return false;
}


class Snake{
    public:
    deque<Vector2>body={Vector2{5,9},Vector2{4,9},Vector2{3,9}};
    Vector2 direction={1,0};
    void Draw(){
        for(size_t i=0;i<body.size();i++){
            float x=body[i].x;
            float y=body[i].y;
            Rectangle segment=Rectangle{x*cellSize,y*cellSize,(float)cellSize,(float)cellSize};
            DrawRectangleRounded(segment,0.6,6,darkGreen);
        }
    }
    void Update(){
        body.pop_back();
        body.push_front(Vector2Add(body[0],direction));

    }
};

class Food{
    public:
    Texture2D texture;  //texture2d to hold pixeldata
        Vector2 position;//raylib vector holder holding x and y;
    //constructor
    Food(){
        Image image= LoadImage("Graphics/food.png");//to get image from file
        ImageResize(&image,cellSize,cellSize);//TO SIZE PNG
        texture = LoadTextureFromImage(image);//pass the image to texture
        UnloadImage(image);
        position=GenerateRandomPos();
        
    }
    //destructor
    ~Food(){
        UnloadTexture(texture);
    }
    void Draw(){//to draw food
        DrawTexture(texture,position.x*cellSize,position.y*cellSize,RED);
    }
    //randomizer
    Vector2 GenerateRandomPos(){
        float x = GetRandomValue(0, cellCount-1);
        float y= GetRandomValue(0, cellCount-1);
        return Vector2{x,y};
    }
};

class Game:public Snake{//single inheritence
    public:
    Food food=Food();
    void Draw(){
        food.Draw();
        Snake::Draw();
    }
    void checkCollisionwithfood(){
        if(Vector2Equals(Snake::body[0],food.position)){
            food.position=food.GenerateRandomPos();
        }
    }
    void Update(){
        Snake::Update();
        checkCollisionwithfood();
    }
    
};




int main () {
    cout<<"starting game";
    InitWindow(cellSize*cellCount,cellSize*cellCount,"Snake game.");
    SetTargetFPS(60);//runs while loop 60 times per sec
    Game game=Game();
    //drawloop
    while(WindowShouldClose()==false){
        BeginDrawing();
        if(eventTrigger(0.2)){  //slows down the events
            game.Update();
        }
        //inputs
        if(IsKeyPressed(KEY_UP)&&game.direction.y!=1){
            game.direction={0,-1};
        }
        if(IsKeyPressed(KEY_DOWN)&&game.direction.y!=-1){
            game.direction={0,1};
        }
        if(IsKeyPressed(KEY_LEFT)&&game.direction.x!=1){
            game.direction={-1,0};
        }
        if(IsKeyPressed(KEY_RIGHT)&&game.direction.x!=-1){
            game.direction={1,0};
        }
        //color
        ClearBackground(green);
        game.Draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;

}