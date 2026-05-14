#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>
#include <algorithm>

using namespace std;

Color green={166,200,100,255};
Color darkGreen={44, 51, 30,255};
//750pixel
int cellSize=20;
int cellCount=30;
int offset = 75;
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
    bool addSegment=false;
    virtual void onCollision() = 0;//pure virtual function call
    void Draw(){
        for(size_t i=0;i<body.size();i++){
            float x=body[i].x;
            float y=body[i].y;
            Rectangle segment=Rectangle{offset+x*cellSize,offset+y*cellSize,(float)cellSize,(float)cellSize};
            DrawRectangleRounded(segment,0.6,6,darkGreen);
        }
    }
    void Update(){
         //add body part
        if(addSegment==true){
            body.push_front(Vector2Add(body[0],direction));
            addSegment=false;
        }else{
            body.pop_back();    
            body.push_front(Vector2Add(body[0],direction)); 
        }
    }
    void Reset(){
    body = {Vector2{6,9},Vector2{5,9},Vector2{4,9}};
    direction={1,0};
    }
    void CheckBodyCollision(){
        for (size_t i = 1; i < body.size(); i++) {
            if (Vector2Equals(body[0], body[i])) {
                onCollision();
            }
    }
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
        position=GenerateRandomPos({});
        
    }
    //destructor
    ~Food(){
        UnloadTexture(texture);
    }
    void Draw(){//to draw food
        DrawTexture(texture,offset+position.x*cellSize,offset+position.y*cellSize,RED);
    }
    //randomizer
    Vector2 GenerateRandomPos(deque<Vector2> snakeBody){
        float x = GetRandomValue(0, cellCount-1);
        float y= GetRandomValue(0, cellCount-1);
        return Vector2{x,y};
    }
};

class Game:public Snake{//single inheritence
    public:
    Food food=Food();
    bool running=true;
    void Draw(){
        food.Draw();
        Snake::Draw();
    }
    void onCollision() override { //overriding and using pure virtual
        GameOver(); 
    }
    void checkCollisionwithfood(){
        if(Vector2Equals(Snake::body[0],food.position)){
            food.position=food.GenerateRandomPos({});
            Snake::addSegment=true;
        }
    }
   void Update() {
    if (running) {
        Snake::Update();
        checkCollisionwithfood();
        Checkcoliwithedges(); 
        CheckBodyCollision();
    }
}
    void GameOver(){
        Snake::Reset();
        food.position=food.GenerateRandomPos(Snake::body);
        running =false;
        
    }

    void Checkcoliwithedges(){
        if(Snake::body[0].x==cellCount || Snake::body[0].x==-1){
    GameOver();
        }else if(Snake::body[0].y==cellCount || Snake::body[0].y==-1){
    GameOver();
    }

}
};




int main () {
    cout<<"starting game";
    InitWindow(2*offset+cellSize*cellCount,2*offset+cellSize*cellCount,"Snake game.");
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
            game.running=true;
        }
        if(IsKeyPressed(KEY_DOWN)&&game.direction.y!=-1){
            game.direction={0,1};
            game.running=true;
        }
        if(IsKeyPressed(KEY_LEFT)&&game.direction.x!=1){
            game.direction={-1,0};
            game.running=true;
        }
        if(IsKeyPressed(KEY_RIGHT)&&game.direction.x!=-1){
            game.direction={1,0};
            game.running=true;
        }
        //color
        ClearBackground(green);
        DrawRectangleLinesEx(Rectangle{(float)offset-5,(float)offset-5,(float)cellSize*cellCount+10,(float)cellSize*cellCount+10},5,darkGreen);
        DrawText("SpicyMango Project", offset-5, 20,40,darkGreen);
        game.Draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;

}