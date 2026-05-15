#include "raylib.h"
#include "stdio.h"

#define NumberOfApples 14     //lets do 14 apples as i dont think they will all be present at the same time
#define TypesOfApples 4
const int ScreenHeight = 720;
const int ScreenWidth = 1280;
float AppleSPeed = 0;
int result = 0;
int Lives = 4;
double SpeedConstant = 0.00165;//Ratio to increase basket speed
/*
    To do list

    (Done)Create a Lives system.
    (Done)Make game more difficult as your score increases ; maybe as score increases have the maximum time between Apple be decreased
    (Done)Draw the basket at the bottom.
    (Almost Done, Fall speed remaining)Make speed independant of the screen resolution.(Future me ,halfway done added lots of Resolution depednant things)
    (Done) Randomize the the time between apple fall.
    (Done)Add some textures and beutify the game.(Dont know how :)  )
    Maybe diffrentiate the struct Apple from the ingame Apple
    (done)Add moving sky background that gets faster as game proceeds
    (partially done)Add a title screen and gameover screen ,with the ability to restart.
    

    In future Add
    Powerups->One power up allows u to move up down as well. another slows apple, another increases score.
    Add diffrent fruits such as add oranges that u have to cut with mouse(Fruit ninja).
    Rotten apples and Golden apples.(low)
    Create a score board. with highscores(low)
    Save scores via filehandling.(priority low)

*/

typedef struct Apple
{
    int x;
    int y;
    int height;
    int width;
    bool Active;
    Texture2D Texture;
}Apple;

typedef struct Background 
{
    Texture2D texture;    
    float Height;         
    float Offset1;        
    float Offset2;        
    float ScrollSpeed;    
} Background;





void BasketMove(Rectangle *Basket , int speed);
bool CheckCollision(Rectangle rec1, Apple Apple);
void RandomSetApple(Apple Apple[]);
void ActivateApple(Apple Apple[],int *PCurrentFrame,int *PLastFrame,int *PChooseAppleToActivate,Texture2D Texture[]);
void AppleFall (Apple Apple[]);//causes activated apple to fall 
void CheckApple(Apple Apple[], int *PLive);
void GameOverScreen(Apple Apple[]);
void InitBackground(Background *Background, Texture2D texture);
void UpdateBackground(Background *Background); 
void DrawBackground(Background *Background); 



int main (void)
{   

   
    
    Rectangle Basket;
    Basket.height= ScreenHeight/6;
    Basket.x = ScreenWidth/2;    //initializing basket :should have made it a struct :( edit: I have made it a struct
    Basket.y = ScreenHeight - Basket.height - ScreenHeight*0.051;// made it a bit higher than the bottom
    Basket.width = ScreenWidth/7;
    float BasketSpeed = 7;
    Background Title;
    Background GameBackground;
    
    //Now lets Initialize them Apple
    Apple Apple[NumberOfApples]; //initializing the size of All Apples
    for(int i = 0 ; i < NumberOfApples; i++)
    {
        Apple[i].height = ScreenHeight/12;
        Apple[i].width = ScreenWidth/16;
    }
    InitWindow(ScreenWidth,ScreenHeight,"APPLE CATCHER 90000");

    SetTargetFPS(60); //in built function
    int FpsCounter;
    int LastFrame = 0;//it stores the time of when the last apple fell
    int CurrentFrame = 0;//counting frames as a way to determine when to make the apple fall, (could have used a better variable name)
    int ChooseAppleToActivate = 0;
    Texture2D TitleScreen = LoadTexture("Title6.png");
    Texture2D PixelHeart = LoadTexture("Heart2.png");
    Texture2D PixelBasket = LoadTexture("Catcher.png");
    Texture2D PixelApple = LoadTexture("Apple.png");
    Texture2D PixelFruits[TypesOfApples];
    PixelFruits[0]= LoadTexture("Apple.png");
    PixelFruits[1]= LoadTexture("orange.png");
    PixelFruits[2]= LoadTexture("green-apple.png");
    PixelFruits[3]= LoadTexture("strawberry.png");
    Texture2D Sky = LoadTexture("SKY3.png");
    InitBackground(&Title,Sky);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);
        
        UpdateBackground(&Title);
        DrawBackground(&Title);
        DrawTexturePro(TitleScreen,(Rectangle){0,0,TitleScreen.width,TitleScreen.height},(Rectangle){0,0,ScreenWidth,ScreenHeight},(Vector2){0,0},0,WHITE);//Drawing My game Title
        EndDrawing();
        printf("Press Enter to continue \n");
        if(IsKeyPressed(KEY_ENTER))
        {
           break; 
        }
    }
    
    
    
    while(!WindowShouldClose())
    {   //Sky logic

        UpdateBackground(&Title);
        if(Lives<1) //Displays End Screen
        {
            GameOverScreen(Apple);
            Title.ScrollSpeed = 2;
            FpsCounter = 0;
            LastFrame = 0;
            CurrentFrame = 0;
            ChooseAppleToActivate = 0;
            BasketSpeed = 7;
        }
        FpsCounter++;                                     //counts total fps since game started
        Title.ScrollSpeed += FpsCounter*((double)(0.00000190));
        if(result<200)
        {// increase speed of apple to a limit
            AppleSPeed = Title.ScrollSpeed;
            BasketSpeed += SpeedConstant;
            

            printf("%lf\n",BasketSpeed);
        }
        CurrentFrame = FpsCounter;//current frame takes the total frames since game start 
        ClearBackground(LIGHTGRAY);//set backrground to Black
        DrawRectangleGradientV(0, 0, ScreenWidth, ScreenHeight, SKYBLUE, DARKBLUE);//Placeholder for drawing a background
        RandomSetApple(Apple);//All non activated apples are taken out of screen to a random position
        ActivateApple(Apple,&CurrentFrame,&LastFrame,&ChooseAppleToActivate,PixelFruits); //activate an apple every few seconds
        AppleFall(Apple);//causes active apple to fall down 
        CheckApple(Apple,&Lives);//check if an apple has fallen down and if it has deactivate it and decrease Lives
        for(int i = 0; i < NumberOfApples; i++)      //check collision, if collision ,increase result and deactivate apple
        {
            if(CheckCollision(Basket, Apple[i]))
            {
                result+=10;
                Apple[i].Active = false;
            }
        }
        BeginDrawing();
        DrawBackground(&Title);

        BasketMove(&Basket , BasketSpeed);      //moves basket duhh
        DrawTexturePro(PixelBasket,
        (Rectangle){40,140,PixelBasket.width-20,PixelBasket.height-120},// some extra adjustments required to match the sprite with the hitbox mostly
        (Rectangle){Basket.x,Basket.y,Basket.width,Basket.height},
        (Vector2){0,0},0,WHITE);
        //DrawRectangle(Basket.x, Basket.y, Basket.width , Basket.height , RED); //Draws the basket or the hitbox idk, shoulda used struct rectangle//old code
        for(int i = 0; i < NumberOfApples ;i++)  //Draws the activated apple
        {
            if(Apple[i].Active)
            {
                DrawTexturePro(Apple[i].Texture
                ,(Rectangle){0,0,Apple[i].Texture.width,Apple[i].Texture.height}
                ,(Rectangle){Apple[i].x,Apple[i].y ,Apple[i].width,Apple[i].height}
                ,(Vector2){0,0},0,WHITE);
                //DrawRectangle(Apple[i].x, Apple[i].y ,Apple[i].width,Apple[i].height, RED ); old code
                
            }
        }
        for(int i = 0; i < Lives; i++)//Display lives
        {
            DrawTexture(PixelHeart,50+64*i,50,WHITE);
           //DrawTexturePro(PixelHeart,(Rectangle){0,0,PixelApple.width,PixelApple.height},(Rectangle){100+100*i,100,50,50},(Vector2){0,0},0,WHITE);
            //DrawCircle(100+100*i,100,50,PINK);
        }
        DrawText(TextFormat("Score = %d",result),ScreenWidth/1.30,ScreenHeight*0.1,50,RED);
        EndDrawing();
    }
    
    UnloadTexture(Title.texture);
    UnloadTexture(PixelHeart);
    UnloadTexture(PixelBasket);
    UnloadTexture(Sky);
    UnloadTexture(PixelApple);
    CloseWindow();
    return 0;
}






bool CheckCollision(Rectangle rec1, Apple Apple)
{
    bool collision = false;

    if ((rec1.x < (Apple.x + Apple.width) && (rec1.x + rec1.width) > Apple.x) &&
        (rec1.y < (Apple.y + Apple.height) && (rec1.y + rec1.height) > Apple.y)) 
        collision = true;

    return collision;
}


void BasketMove(Rectangle *Basket , int speed)//user input
{
    
        if(IsKeyDown(KEY_LEFT))
        {
            if(Basket->x>0)
            Basket->x -= speed;
        }
        else if(IsKeyDown(KEY_RIGHT))
        {
            if((Basket->x)<ScreenWidth-Basket->width)//preventing out of bound
            Basket->x += speed;
        }
}


void RandomSetApple(Apple Apple[]) //Goes throught the whole struct apple and changes position of inactive  apples to out of screen
{
    for(int i = 0; i < NumberOfApples; i++)// No need for total as it is stored in numberofaplle
    {
        if(!Apple[i].Active )//either 0 , 1
        {
            Apple[i].x = GetRandomValue(50,ScreenWidth-50); //replace 50 with something to determine the x position of ball.
            Apple[i].y = -100;
        }
    }    
}

void ActivateApple(Apple Apple[],int *PCurrentFrame,int *PLastFrame,int *PChooseAppleToActivate,Texture2D Texture[])
{
    static int FramesBetweenApple = 120;
    int MaximumFrameBetweenApple;
    int MinimumFramesBetweenApple = 50;
    if(result>200)   // Varying falling apples with Results
    {
        MaximumFrameBetweenApple = 75;
        MinimumFramesBetweenApple = 40;
    }
    else if (result>150)
    {
        MaximumFrameBetweenApple = 90;
    }
    else if (result>120)
    {
        MaximumFrameBetweenApple = 120;
    }
    else
    {
        MaximumFrameBetweenApple = 180;
    }
    if((*PCurrentFrame - *PLastFrame == FramesBetweenApple))// every 2 seconds activates an appple
       {
            Apple[*PChooseAppleToActivate].Texture = Texture[GetRandomValue(0,TypesOfApples)];
            Apple[*PChooseAppleToActivate].Active = 1;
            *PLastFrame = *PCurrentFrame;
            *PChooseAppleToActivate+=1; // now next apple will be activated
            *PChooseAppleToActivate = *PChooseAppleToActivate%NumberOfApples; // the apple should be choosen from 0 to number of apples, not more then number of apples
            FramesBetweenApple = GetRandomValue(MinimumFramesBetweenApple,MaximumFrameBetweenApple); //creates some random time between apple activation
            printf("\n Apple activated = %d\n", *PChooseAppleToActivate);
       }
}



void AppleFall (Apple Apple[])//causes activated apple to fall down
{
    
    for(int i = 0; i < NumberOfApples; i++) //causes activated apple to fall down
    {
        if(Apple[i].Active )  //if apple is active it will fall down
        {
            Apple[i].y += AppleSPeed; //apples falls n unit down every frame
        }
    }
}

void CheckApple(Apple Apple[],int *PLives) // Check li
{
    for(int i = 0 ; i < NumberOfApples; i++)         //inactivates apple that reach the end
    {
        if(Apple[i].y > 700)//Change 700 to be independant of screen resolution
        {
            printf(" i = %d, y = %d , active =%d", i , Apple[i].y , Apple[i].Active);
            Apple[i].Active = false;
            *PLives-=1;
            printf(" i = %d, y = %d , active =%d", i , Apple[i].y , Apple[i].Active);

        }
    }
}

void GameOverScreen(Apple Apple[]) 
{
    while (!WindowShouldClose()) 
    {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawText("GAME OVER", ScreenWidth / 2 - 100, ScreenHeight / 2 - 50, 40, RED);
        DrawText(TextFormat("Your Score: %d", result), ScreenWidth / 2 - 100, ScreenHeight / 2, 20, WHITE);
        DrawText("Press R to Restart", ScreenWidth / 2 - 100, ScreenHeight / 2 + 30, 20, WHITE);
        DrawText("Press ESC to Exit", ScreenWidth / 2 - 100, ScreenHeight / 2 + 60, 20, WHITE);
        EndDrawing();

        if (IsKeyPressed(KEY_R)) 
        {
            // Reset game state
            Lives = 3; 
            result = 0; 

            // Reset apples
            for (int i = 0; i < NumberOfApples; i++) 
            {   
                
                Apple[i].Active = false; // Deactivate all apples
                Apple[i].x = 0; // Reset position
                Apple[i].y = -100; // Move off-screen
            }

            break; // Exit the game over screen and restart the game
        }
        if (IsKeyPressed(KEY_ESCAPE)) 
        {
            CloseWindow(); // Exit the game
        }
    }
}


 void InitBackground(Background *Background, Texture2D texture)
{
  
    Background->texture = texture;
    Background->Height = texture.height * (float)ScreenWidth / texture.width; // USe the ratio gained to scale heigh
    Background->Offset1 = 0; // First background starts at 0
    Background->Offset2 = -Background->Height; // Second background starts above the first
    Background->ScrollSpeed = 2.0f; //starting scroll speed
}
void UpdateBackground(Background *Background) 
{

    /*
    so lets scroll the background down but since the background would end after some time lets create another bakcground sky 2 that that is also moving behind it
    when sky 1 moves out of screen it would be teleported to behing sky 2 conitiniuing the process
    */

    //make both background go down
    Background->Offset1 += Background->ScrollSpeed;
    Background->Offset2 += Background->ScrollSpeed;

    //reset position if they go out of screen
    if (Background->Offset1 >= Background->Height)
    {
        Background->Offset1 = Background->Offset2 - Background->Height;
    }
    if (Background->Offset2 >= Background->Height)
    {
        Background->Offset2 = Background->Offset1 - Background->Height;
    }
}


 void DrawBackground(Background *Background) 
 {
    // Draw Sky 1
    DrawTexturePro(
        Background->texture,
        (Rectangle){0, 0, Background->texture.width, Background->texture.height},
        (Rectangle){0, Background->Offset1, ScreenWidth, Background->Height},
        (Vector2){0, 0},
        0,
        WHITE
    );

    //Draw sky 2
    DrawTexturePro(
        Background->texture,
        (Rectangle){0, 0, Background->texture.width, -Background->texture.height}, 
        (Rectangle){0, Background->Offset2, ScreenWidth, Background->Height},
        (Vector2){0, 0},
        0,
        WHITE
    );
}