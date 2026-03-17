#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define RED "\x1B[31m"
#define GRN "\x1B[32m"
#define YEL "\x1B[33m"
#define BLU "\x1B[34m"
#define MAG "\x1B[35m"
#define CYN "\x1B[36m"
#define WHT "\x1B[37m"
#define ORA "\033[1;31m"
#define RESET "\x1B[0m"


#define FILE_LEN 72 //the file has to be exactly 72 characters long 
#define DEBUG 1

/*Still need to implement:
-The pay function in all its glory
-the play_card function that gives you the prompt of witch card do you want to play and plays it
-things related to the wonder
-the battle phase
-the green cards functions
-plobably lots of other things
*/

struct wonder_struct // Will use functions to know what you have to pay and the rewards you get for building a wonder
{
    char name[35];
    int id;          /*1-The Colossus of Rhodes          2-The Lighthouse of Alexandria            3-The Temple of Artemis in 
    Ephesus 4-The Hanging Gardens of Babylon           5-The Statue of Zeus in Olympia 
    6-The Mausoleum of Halicarnassus       7-The Pyramids of Giza*/

    int stage;      //from 0 to 3, goes up if you work on it 
};
typedef struct wonder_struct WONDER_t;

struct player_struct
{
    int player_number;
    WONDER_t wonder;

    int hand[8];

    int coins;
    int wood,ore,stone,clay;
    int carpet,glass,papyrus; 
    int army;
    int green_sextant,green_gear,green_brick;
    int win_points;

    bool has_wood_clay;
    bool has_stone_clay;
    bool has_clay_ore;
    bool has_stone_wood;
    bool has_w_o_s_c; // This is for the lighthouse wonder

    bool has_shop_left;
    bool has_shop_right;
    bool has_shop_lux;

}p[4];

typedef struct player_struct PLAYER_t;

void deal_hands(char cards[])
{
    for(int pl_nr=0;pl_nr<=3;pl_nr++)
    {
        for(int i=0;i<=6;i++)
        {
            sscanf(cards,"%d %[^\n]",&p[pl_nr].hand[i],cards);
        }
    }
}

void swapArray(int arr1[], int arr2[]) {
    int temp;
    for(int i=0;i<=6;i++)
    {
        temp=arr1[i];
        arr1[i]=arr2[i];
        arr2[i]=temp;
    }
}
void swap_hands (void)
{
    for(int i=0;i<=2;i++)
    {
        swapArray(p[i].hand,p[i+1].hand);  
    }
}

void debug_print_cards (void)
{
    for(int i=0;i<=3;i++)
    {
        printf("Player %d has the following cards: ",i);
        for(int j=0;j<=6;j++)
        {
            printf("%d ",p[i].hand[j]);
        }
        printf("\n");
    }
}
void debug_print_wonders(void)
{
    for(int i=0;i<=3;i++)
        printf("Player nr %d has the wonder %s and that wonder has the id %d, the wonder is at stage %d\n",i,p[i].wonder.name,p[i].wonder.id,p[i].wonder.stage);
}
void print_wonder_details(PLAYER_t player)
{
    printf("Your wonder is %s\n",player.wonder.name);
    int wonder_type=player.wonder.id;
    int stage=player.wonder.stage;
    switch (wonder_type)
    {
    case 1:
        switch (stage)
        {
        case 0:
            printf("You need 2 wood to get 3 winning points\n");
            break;
        case 1:
            printf("You need 3 clay to get 2 army power\n");
            break;
        case 2:
            printf("You need 4 ore to get 7 winning points\n");
            break;
        case 3:
            printf("The colosus stands tall! Great job!\n");
            break;
        default:
            break;
        }
        break;
    case 2:
        switch (stage)
        {
        case 0:
            printf("You need 2 stone to get 3 winning points\n");
            break;
        case 1:
            printf("You need 2 ore to get 1 of any common resource(wood/stone/ore/clay)\n");
            break;
        case 2:
            printf("You need 2 glass to get 7 winning points\n");
            break;
        case 3:
            printf("The lighthouse can now be seen from 100 miles away! Great job!\n");
            break;
        default:
            break;
        }
        break;
    case 3:
        switch (stage)
        {
        case 0:
            printf("You need 2 stone to get 3 winning points\n");
            break;
        case 1:
            printf("You need 2 wood to get 9 coins\n");
            break;
        case 2:
            printf("You need 2 papyrus to get 7 winning points\n");
            break;
        case 3:
            printf("Hunters from all over the world come here to pray to Artemis! Great job!\n");
            break;
        default:
            break;
        }
        break;
    case 4:
        switch (stage)
        {
        case 0:
            printf("You need 2 clay to get 3 winning points\n");
            break;
        case 1:
            printf("You need 3 wood to get 1 of any green card(sextant, brick or gear)\n");
            break;
        case 2:
            printf("You need 4 clay to get 7 winning points\n");
            break;
        case 3:
            printf("One harvest from your garden can now feed the entire kingdom for 10 years! Great job!\n");
            break;
        default:
            break;
        }
        break;
    case 5:
        switch (stage)
        {
        case 0:
            printf("You need 2 wood to get 3 winning points\n");
            break;
        case 1:
            printf("You need 2 stone to get new power, the ability to play any card that has a color that you do not have in your city for free\n"); //I highly doubt I can implement this
            break;
        case 2:
            printf("You need 2 ore to get 7 winning points\n");
            break;
        case 3:
            printf("Zeus himself is impressed with your work! Great job!\n");
            break;
        default:
            break;
        }
        break;
    case 6:
        switch (stage)
        {
        case 0:
            printf("You need 2 clay to get 3 winning points\n");
            break;
        case 1:
            printf("You need 3 ore to be able to play any card that was discarded(for free)\n");
            break;
        case 2:
            printf("You need 2 carpet to get 7 winning points\n");
            break;
        case 3:
            printf("The mausoleum is so amazing, future monuments that enclose a burial chamber will be called mausolea (sg. mausoleum)! Great job!\n");
            break;
        default:
            break;
        }
        break;
    case 7:
        switch (stage)
        {
        case 0:
            printf("You need 2 stone to get 3 winning points\n");
            break;
        case 1:
            printf("You need 3 wood to get 5 winning points\n");
            break;
        case 2:
            printf("You need 4 stone to get 7 winning points\n");
            break;
        case 3:
            printf("The pyramids are so marvelous, future civilisations think that they were build by aliens! Great job!\n");
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}

void print_all(PLAYER_t player)
{
    /*
    * Player number x:
    * Wonder: Pyramids
    * Available cards: c1 c2 c3 c4 c5 c6 c7
    * 
    * Winnin' points:p
    * Army power:a
    *
    * Available resources:
    * Coins:c
    * Wood:w
    * Clay:c
    * Stone:s
    * Ore:o
    *
    * carpet:w
    * Glass:g
    * papyrus:p
    *
    * Green cards (Only if you have more then 1)
    * 
    * The other build cards
    * */
    printf("\n\n\nPlayer number %d:\n",player.player_number+1);
    printf("Wonder: %s\n",player.wonder.name);
    printf(RED "Available cards: ");
    for(int i=0;i<=6;i++)
        if(player.hand[i]!=0)
            printf("%d ",player.hand[i]);

    printf(BLU "\n\nWinin' points: %d\n" RESET, player.win_points);
    printf(RED "Army tier: %d\n\n" RESET, player.army);

    printf(RESET  "Available resources:\n");
    printf(YEL "Coins: %d\n" RESET, player.coins);
    printf(GRN "Wood: %d\n" RESET, player.wood);
    printf("Clay: %d\n",player.clay);   //Needs a color
    printf("Stone: %d\n",player.stone); //Needs a color
    printf("Ore: %d\n\n", player.ore);  //Needs a color

    printf(WHT "carpet: %d\n" RESET,player.carpet);
    printf(CYN "Glass: %d\n" RESET,player.glass);
    printf(ORA "papyrus: %d\n\n" RESET,player.papyrus); 

    if(player.green_brick)
        printf(GRN "Bricks: %d\n" RESET, player.green_brick);
    if(player.green_sextant)
        printf(GRN "Sextants: %d\n" RESET, player.green_sextant);
    if(player.green_gear)
        printf(GRN "Gears: %d\n" RESET, player.green_gear);

    if(player.has_shop_left || player.has_shop_right || player.has_shop_lux || player.has_clay_ore || player.has_stone_wood || player.has_wood_clay || player.has_stone_clay || player.has_w_o_s_c)
    {
        printf("\nPlayer has the following special buildings:\n");
        if(player.has_shop_left)
            printf(YEL "Shop to the left\n" RESET);
        if(player.has_shop_right)
            printf(YEL "Shop to the right\n" RESET);
        if(player.has_shop_lux)
            printf(YEL "Shop for luxuries\n" RESET);
        if(player.has_clay_ore)
            printf(MAG "Clay/Ore generator\n" RESET);
        if(player.has_stone_wood)
            printf(MAG "Stone/Wood generator\n" RESET);
        if(player.has_wood_clay)
            printf(MAG "Wood_Clay generator\n" RESET);
        if(player.has_stone_clay)
            printf(MAG "Stone/Clay generator\n" RESET);
        if(player.has_w_o_s_c)
            printf(MAG "Common resource generator\n" RESET);
    }
    putchar('\n');
    print_wonder_details(player);
}

int see_nr_resource (int pl_nr,char resource[])
{
    int count;
    if(strcmp(resource,"wood")==0)
    {
        count = p[pl_nr].wood + p[pl_nr].has_wood_clay + p[pl_nr].has_stone_wood + p[pl_nr].has_w_o_s_c;
        return count;
    }
    if(strcmp(resource,"ore")==0)
    {
        count = p[pl_nr].ore + p[pl_nr].has_clay_ore + p[pl_nr].has_w_o_s_c;
        return count;
    }
    if(strcmp(resource,"stone")==0)
    {
        count = p[pl_nr].stone + p[pl_nr].has_stone_clay + p[pl_nr].has_stone_wood + p[pl_nr].has_w_o_s_c;
        return count;
    }
    if(strcmp(resource,"clay")==0)
    {
        count = p[pl_nr].clay + p[pl_nr].has_clay_ore + p[pl_nr].has_wood_clay + p[pl_nr].has_stone_clay + p[pl_nr].has_w_o_s_c;
        return count;
    }
    if(strcmp(resource,"carpet")==0)
    {
        count = p[pl_nr].carpet;
        return count;
    }
    if(strcmp(resource,"glass")==0)
    {
        count = p[pl_nr].glass;
        return count;
    }
    if(strcmp(resource,"papyrus")==0)
    {
        count = p[pl_nr].papyrus;
        return count;
    }
    else
    {
        printf("the resource %s does not exist\n",resource);
        return -1;
    }
}

int pay (int pl_nr,char resource[],int count_res) // returns 1 on succes, 0 otherwise
{
    int pl_left=pl_nr-1; // I use this so to make player 0 be the right neighbor of player 4 
    if (pl_left==-1)
        pl_left=3;
    int pl_right=(pl_nr+1)%4;

    int nr_res_player_has;
    int nr_res_player_left_has;
    int nr_res_player_right_has;

    int price_left=2-p[pl_nr].has_shop_left;
    int price_right=2-p[pl_nr].has_shop_right;
    int price_lux= 2-p[pl_nr].has_shop_lux;

    if(strcmp(resource,"wood")==0)
    {
        nr_res_player_has=see_nr_resource(pl_nr,"wood");
        if( nr_res_player_has >= count_res)
            return 1; 
        else //need to compute the left, the right, check if the player has any shops etc,
             //  will return 1 if he has bought the resources necesarry and 0 if he can't pay for the card
        {
            nr_res_player_left_has=see_nr_resource(pl_left,"wood");
            nr_res_player_right_has=see_nr_resource(pl_right,"wood");

            if(nr_res_player_has+nr_res_player_left_has >= count_res)
            {
                if( p[pl_nr].coins >= price_left * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the left neighbour
                {
                    p[pl_nr].coins -= price_left * (count_res - nr_res_player_has);
                    p[pl_left].coins += price_left * (count_res - nr_res_player_has);
                    return 1;
                }
            }

            if(nr_res_player_has+nr_res_player_right_has >= count_res)
            {
                if( p[pl_nr].coins >= price_right * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the right neighbour
                    {
                        p[pl_nr].coins -= price_right * (count_res - nr_res_player_has);
                        p[pl_right].coins += price_right * (count_res - nr_res_player_has);
                        return 1;
                    }
            }

            return 0; // this means the player cannot pay and should be forced to discard
        }
    }
    if(strcmp(resource,"ore")==0)
    {
        nr_res_player_has=see_nr_resource(pl_nr,"ore");
        if( nr_res_player_has >= count_res)
            return 1; 
        else //need to compute the left, the right, check if the player has any shops etc,
             //  will return 1 if he has bought the resources necesarry and 0 if he can't pay for the card
        {
            nr_res_player_left_has=see_nr_resource(pl_left,"ore");
            nr_res_player_right_has=see_nr_resource(pl_right,"ore");

            if(nr_res_player_has+nr_res_player_left_has >= count_res) 
            {
                if( p[pl_nr].coins >= price_left * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the left neighbour
                {
                    p[pl_nr].coins -= price_left * (count_res - nr_res_player_has);
                    p[pl_left].coins += price_left * (count_res - nr_res_player_has);
                    return 1;
                }
            }

            if(nr_res_player_has+nr_res_player_right_has >= count_res)
            {
                if( p[pl_nr].coins >= price_right * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the right neighbour
                    {
                        p[pl_nr].coins -= price_right * (count_res - nr_res_player_has);
                        p[pl_right].coins += price_right * (count_res - nr_res_player_has);
                        return 1;
                    }
            }

            return 0; // this means the player cannot pay and should be forced to discard
        }
    }
    if(strcmp(resource,"stone")==0)
    {
        nr_res_player_has=see_nr_resource(pl_nr,"stone");
        if( nr_res_player_has >= count_res)
            return 1; 
        else //need to compute the left, the right, check if the player has any shops etc,
             //  will return 1 if he has bought the resources necesarry and 0 if he can't pay for the card
        {
            nr_res_player_left_has=see_nr_resource(pl_left,"stone");
            nr_res_player_right_has=see_nr_resource(pl_right,"stone");

            if(nr_res_player_has+nr_res_player_left_has >= count_res) 
            {
                if( p[pl_nr].coins >= price_left * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the left neighbour
                {
                    p[pl_nr].coins -= price_left * (count_res - nr_res_player_has);
                    p[pl_left].coins += price_left * (count_res - nr_res_player_has);
                    return 1;
                }
            }

            if(nr_res_player_has+nr_res_player_right_has >= count_res)
            {
                if( p[pl_nr].coins >= price_right * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the right neighbour
                    {
                        p[pl_nr].coins -= price_right * (count_res - nr_res_player_has);
                        p[pl_right].coins += price_right * (count_res - nr_res_player_has);
                        return 1;
                    }
            }

            return 0; // this means the player cannot pay and should be forced to discard
        }
    }
    if(strcmp(resource,"clay")==0)
    {
        nr_res_player_has=see_nr_resource(pl_nr,"clay");
        if( nr_res_player_has >= count_res)
            return 1; 
        else //need to compute the left, the right, check if the player has any shops etc,
             //  will return 1 if he has bought the resources necesarry and 0 if he can't pay for the card
        {
            nr_res_player_left_has=see_nr_resource(pl_left,"clay");
            nr_res_player_right_has=see_nr_resource(pl_right,"clay");

            if(nr_res_player_has+nr_res_player_left_has >= count_res) 
            {
                if( p[pl_nr].coins >= price_left * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the left neighbour
                {
                    p[pl_nr].coins -= price_left * (count_res - nr_res_player_has);
                    p[pl_left].coins += price_left * (count_res - nr_res_player_has);
                    return 1;
                }
            }

            if(nr_res_player_has+nr_res_player_right_has >= count_res)
            {
                if( p[pl_nr].coins >= price_right * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the right neighbour
                    {
                        p[pl_nr].coins -= price_right * (count_res - nr_res_player_has);
                        p[pl_right].coins += price_right * (count_res - nr_res_player_has);
                        return 1;
                    }
            }

            return 0; // this means the player cannot pay and should be forced to discard
        }
    }
    if(strcmp(resource,"carpet")==0)
    {
        nr_res_player_has=see_nr_resource(pl_nr,"carpet");
        if( nr_res_player_has >= count_res)
            return 1; 
        else //need to compute the left, the right, check if the player has any shops etc,
             //  will return 1 if he has bought the resources necesarry and 0 if he can't pay for the card
        {
            nr_res_player_left_has=see_nr_resource(pl_left,"carpet");
            nr_res_player_right_has=see_nr_resource(pl_right,"carpet");
            printf("Player %d (in game +1) has %d carpet\n",pl_left,nr_res_player_left_has);

            if(nr_res_player_has+nr_res_player_left_has >= count_res) 
            {
                if( p[pl_nr].coins >= price_lux * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the left neighbour
                {
                    p[pl_nr].coins -= price_lux * (count_res - nr_res_player_has);
                    p[pl_left].coins += price_lux * (count_res - nr_res_player_has);
                    return 1;
                }
            }

            if(nr_res_player_has+nr_res_player_right_has >= count_res)
            {
                if( p[pl_nr].coins >= price_lux * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the right neighbour
                    {
                        p[pl_nr].coins -= price_lux * (count_res - nr_res_player_has);
                        p[pl_right].coins += price_lux * (count_res - nr_res_player_has);
                        return 1;
                    }
            }

            return 0; // this means the player cannot pay and should be forced to discard
        }
    }
    if(strcmp(resource,"glass")==0)
    {
        nr_res_player_has=see_nr_resource(pl_nr,"glass");
        if( nr_res_player_has >= count_res)
            return 1; 
        else //need to compute the left, the right, check if the player has any shops etc,
             //  will return 1 if he has bought the resources necesarry and 0 if he can't pay for the card
        {
            nr_res_player_left_has=see_nr_resource(pl_left,"glass");
            nr_res_player_right_has=see_nr_resource(pl_right,"glass");

            if(nr_res_player_has+nr_res_player_left_has >= count_res) 
            {
                if( p[pl_nr].coins >= price_lux * (count_res - nr_res_player_has) ) // this means player can buy the resources he needs from the left neighbour
                {
                    p[pl_nr].coins -= price_lux * (count_res - nr_res_player_has);
                    p[pl_left].coins += price_lux * (count_res - nr_res_player_has);
                    return 1;
                }
            }

            if(nr_res_player_has+nr_res_player_right_has >= count_res)
            {
                if( p[pl_nr].coins >= price_lux * (count_res - nr_res_player_has) ) // this means player can buy the resources he needs from the right neighbour
                    {
                        p[pl_nr].coins -= price_lux * (count_res - nr_res_player_has);
                        p[pl_right].coins += price_lux * (count_res - nr_res_player_has);
                        return 1;
                    }
            }

            return 0; // this means the player cannot pay and should be forced to discard
        }
    }
    if(strcmp(resource,"papyrus")==0)
    {
        nr_res_player_has=see_nr_resource(pl_nr,"papyrus");
        if( nr_res_player_has >= count_res)
            return 1; 
        else //need to compute the left, the right, check if the player has any shops etc,
             //  will return 1 if he has bought the resources necesarry and 0 if he can't pay for the card
        {
            nr_res_player_left_has=see_nr_resource(pl_left,"papyrus");
            nr_res_player_right_has=see_nr_resource(pl_right,"papyrus");

            if(nr_res_player_has+nr_res_player_left_has >= count_res) 
            {
                if( p[pl_nr].coins >= price_lux * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the left neighbour
                {
                    p[pl_nr].coins -= price_lux * (count_res - nr_res_player_has);
                    p[pl_left].coins += price_lux * (count_res - nr_res_player_has);
                    return 1;
                }
            }

            if(nr_res_player_has+nr_res_player_right_has >= count_res)
            {
                if( p[pl_nr].coins >= price_lux * (count_res - nr_res_player_has) ) // this means player can buy the resources he neads from the right neighbour
                    {
                        p[pl_nr].coins -= price_lux * (count_res - nr_res_player_has);
                        p[pl_right].coins += price_lux * (count_res - nr_res_player_has);
                        return 1;
                    }
            }

            return 0; // this means the player cannot pay and should be forced to discard
        }
    }
    else
    {
        printf("the resource %s does not exist\n",resource);
        return -1;
    }
}

void discard (PLAYER_t *player)
{
    printf(RED "Card was discarded\n" RESET);
    player->coins+=3;
}

//The simple resources
void playc1 (PLAYER_t *player) {(*player).wood++;}
void playc2 (PLAYER_t *player) {(*player).stone++;}
void playc3 (PLAYER_t *player) {(*player).clay++;}
void playc4 (PLAYER_t *player) {(*player).ore++;}
void playc5 (PLAYER_t *player) {(*player).carpet++;}
void playc6 (PLAYER_t *player) {(*player).glass++;}
void playc7 (PLAYER_t *player) {(*player).papyrus++;}

//The payed resources 
void playc8 (PLAYER_t *player) 
{
    if(player->coins>=1)
    {
        player->has_wood_clay=true;
        player->coins--;    
    }
    else 
        discard (player);
}
void playc9 (PLAYER_t *player) 
{
    if(player->coins>=1)
    {
        player->has_stone_clay=true;
        player->coins--;    
    }
    else 
        discard (player);
}
void playc10 (PLAYER_t *player) 
{
    if(player->coins>=1)
    {
        player->has_clay_ore=true;
        player->coins--;    
    }
    else 
        discard (player);
}
void playc11 (PLAYER_t *player) 
{
    if(player->coins>=1)
    {
        player->has_stone_wood=true;
        player->coins--;    
    }
    else 
        discard (player);
}

//the point-givers
void playc12 (PLAYER_t *player) {player->win_points+=3;}
void playc13 (PLAYER_t *player)
{
    if(pay(player->player_number,"stone",1))
        player->win_points+=3;
    else
        discard(player);
}
void playc14 (PLAYER_t *player) {player->win_points+=2;}

//shop related
void playc15 (PLAYER_t *player) {player->coins+=5;}
void playc16 (PLAYER_t *player) {player->has_shop_left=true;}
void playc17 (PLAYER_t *player) {player->has_shop_right=true;}
void playc18 (PLAYER_t *player) {player->has_shop_lux=true;}

//army related
void playc19 (PLAYER_t *player) 
{
    if(pay(player->player_number,"wood",1))
        player->army++;
    else
        discard(player);
}
void playc20 (PLAYER_t *player)
{
    if(pay(player->player_number,"ore",1))
        player->army++;
    else
        discard(player);
}
void playc21 (PLAYER_t *player)
{
    if(pay(player->player_number,"clay",1))
        player->army++;
    else
        discard(player);
}

//green cards
void playc22(PLAYER_t *player)
{
    if (pay(player->player_number,"carpet",1))
        player->green_sextant++;
    else
        discard(player);
}
void playc23(PLAYER_t *player)
{
    if(pay(player->player_number,"glass",1))
        player->green_gear++;
    else
        discard(player);
}
void playc24(PLAYER_t *player)
{
    if(pay(player->player_number,"papyrus",1))
        player->green_brick++;
    else
        discard(player);
}

void build_wonder(PLAYER_t *player) 
{
    int ID = player->wonder.id;
    int STAGE = player->wonder.stage;

    switch (ID)
    {
    case 1:
        switch (STAGE)
        {
        case 0:
            if(pay(player->player_number,"wood",2))
            {
                player->win_points+=3;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
            break;
        case 1:
            if(pay(player->player_number,"clay",3))
            {
                player->army+=2;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
            break;
        case 2:
            if(pay(player->player_number,"ore",4))
            {
                player->win_points+=7;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
            break;
        default:
            break;
        }
        break;
    case 2:
        switch (STAGE)
        {
        case 0:
            if(pay(player->player_number,"stone",2))
            {
                player->win_points+=3;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 1:
            if(pay(player->player_number,"ore",2))
            {
                player->has_w_o_s_c=true;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 2:
            if(pay(player->player_number,"glass",2))
            {
                player->win_points+=7;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        default:
            break;
        }
        break;
    case 3:
        switch (STAGE)
        {
        case 0:
            if(pay(player->player_number,"stone",2))
            {
                player->win_points+=3;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 1:
            if(pay(player->player_number,"wood",2))
            {
                player->coins+=9;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 3:
            if(pay(player->player_number,"papyrus",2))
            {
                player->win_points+=7;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        default:
            break;
        }
        break;
    case 4:
        switch (STAGE)
        {
        case 0:
            if(pay(player->player_number,"clay",2))
            {
                player->win_points+=3;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 1:
            if(pay(player->player_number,"wood",3))
            {
                int type=0;
                printf(GRN "Choose your resource : 1-sextant 2-brick 3-grear\n" RESET);
                scanf("%d",&type);
                switch (type)
                {
                case 1:
                    printf("Succesfully gotten a sextant\n");
                    player->green_sextant++;
                    break;
                case 2:
                    printf("Succsesfully gotten a brick\n");
                    player->green_brick++;
                    break;
                case 3:
                    printf("Succesfully gotten a gear\n");
                    player->green_gear++;
                    break;
                default:
                    printf("That was not one of the choices...Oh well, guess you'll get a brick\n");
                    player->green_brick++;
                    break;
                }
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 2:
            if(pay(player->player_number,"clay",4))
            {
                player->win_points+=7;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        default:
            break;
        }
        break;
    case 5:
        switch (STAGE)
        {
        case 0:
            if(pay(player->player_number,"wood",2))
            {
                player->win_points+=3;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 1:
            if(pay(player->player_number,"stone",2))
            {
                //RETURN HERE
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 2:
            if(pay(player->player_number,"ore",2))
            {
                player->win_points+=7;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        
        default:
            break;
        }
        break;
    case 6:
        switch (STAGE)
        {
        case 0:
            if(pay(player->player_number,"clay",2))
            {
                player->win_points+=3;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 1:
            if(pay(player->player_number,"ore",3))
            {
                //RETURN HERE
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 2:
            if(pay(player->player_number,"carpet",2))
            {
                player->win_points+=7;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        
        default:
            break;
        }
        break;
    case 7:
        switch (STAGE)
        {
        case 0:
            if(pay(player->player_number,"stone",2))
            {
                player->win_points+=3;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 1:
            if(pay(player->player_number,"wood",3))
            {
                player->win_points+=5;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        case 2:
            if(pay(player->player_number,"stone",4))
            {
                player->win_points+=7;
                printf("Construction complete!\n");
                player->wonder.stage++;
            }
            else
            {
                discard(player);
                printf("Epic fail :>\n");
            }
        break;
        
        default:
            break;
        }
        break;
    default:
        break;
    }
}

void play_card(PLAYER_t *player)
{
    printf("Your choices are:\n");
    for (int i=0 ; i<=6 ; i++)
    {
        switch (player->hand[i])
        {
        case 1: printf("1: +1 wood\n"); break;   //I would love to make these brown
        case 2: printf("2: +1 stone\n"); break;
        case 3: printf("3: +1 clay\n"); break;
        case 4: printf("4: +1 ore\n"); break;
        case 5: printf("5: +1 carpet\n"); break;
        case 6: printf("6: +1 glass\n"); break;
        case 7: printf("7: +1 papyrus\n"); break;
        case 8: printf("8: wood or clay generator " YEL "Cost:1g\n" RESET); break;
        case 9: printf("9: stone or clay generator " YEL "Cost:1g\n" RESET); break;
        case 10: printf("10: clay or ore generator " YEL "Cost:1g\n" RESET); break;
        case 11: printf("11: stone or wood generator " YEL "Cost:1g\n" RESET); break;
        case 12: printf(CYN "12: 3 win-points\n" RESET); break;
        case 13: printf(CYN "13: 3 win-points " RESET YEL"Cost: 1 stone\n" RESET); break;
        case 14: printf(CYN "14: 2 win-points\n" RESET); break;
        case 15: printf(YEL "15: 5 coins\n" RESET); break;
        case 16: printf(YEL "16: shop for basic resources to the left\n" RESET); break;
        case 17: printf(YEL "17: shop for basic resources to the right\n" RESET); break;
        case 18: printf(YEL "18: shop for luxury goods\n" RESET); break;
        case 19: printf(RED "19: +1 to army" RESET YEL " Cost: 1 wood\n" RESET); break;
        case 20: printf(RED "20: +1 to army" RESET YEL " Cost: 1 ore\n" RESET); break;
        case 21: printf(RED "21: +1 to army" RESET YEL " Cost: 1 clay\n" RESET); break;
        case 22: printf(GRN "22: +1 to sextants" RESET YEL " Cost: 1 carpet\n" RESET); break;
        case 23: printf(GRN "23: +1 to gears" RESET YEL " Cost: 1 glass\n" RESET); break;
        case 24: printf(GRN "24: +1 to bricks" RESET YEL " Cost: 1 papyrus\n" RESET); break;
        default: break;
        }
    }

    int card_id;
    int place_in_hand;
    bool is_in_hand=false;
    scanf("%d",&card_id);
    printf("You just chose card #%d\n",card_id);
    
    for(int i=0 ; i<=6 ; i++) // check if the card is in your hand 
        if(player->hand[i]==card_id)
        {
            is_in_hand=true;
            place_in_hand=i;
        }
    if(!is_in_hand)
    {
        printf("That card is invalid \n As punishment we'll choose for you\n");
        for(int i=0;i<=6;i++)
            if(player->hand[i]!=0)
            {
                card_id=player->hand[i];
                place_in_hand=i;
            }
    }

    int play_type;
    printf("What do you want do do with that card?\n1-build it\n2-discard it\n3-use it to build-up your wonder\n");
    scanf("%d",&play_type);
    player->hand[place_in_hand]=0;

    if(play_type==1)
    {
        printf("In play: card #%d\n",card_id);
        
        switch (card_id)
        {
        case 1: playc1(player); break;
        case 2: playc2(player); break;
        case 3: playc3(player); break;
        case 4: playc4(player); break;
        case 5: playc5(player); break;
        case 6: playc6(player); break;
        case 7: playc7(player); break;
        case 8: playc8(player); break;
        case 9: playc9(player); break;
        case 10: playc10(player); break;
        case 11: playc11(player); break;
        case 12: playc12(player); break;
        case 13: playc13(player); break;
        case 14: playc14(player); break;
        case 15: playc15(player); break;
        case 16: playc16(player); break;
        case 17: playc17(player); break;
        case 18: playc18(player); break;
        case 19: playc19(player); break;
        case 20: playc20(player); break;
        case 21: playc21(player); break;
        case 22: playc22(player); break;
        case 23: playc23(player); break;
        case 24: playc24(player); break;
        default: break;
        }
    }
    else if (play_type==2)
    {
        discard(player);
    }
    else if (play_type==3)
    {
        build_wonder(player);
    }
    else
    {
        printf("That was not a valid choice, I'll guess we'll have to discard it\n");
        discard(player);
    }
}

int battle(int pl_num)
{
    int points=0;
    int pl_left=pl_num-1;
    if (pl_left==-1)
        pl_left=3;
    int pl_right=(pl_num+1)%4;

    if (p[pl_num].army>p[pl_left].army)
        points++;
    else if (p[pl_num].army<p[pl_left].army)
        points--;

    if (p[pl_num].army>p[pl_right].army)
        points++;
    else if (p[pl_num].army<p[pl_right].army)
        points--;  
    
    return points;
}
int add_green(int pl_num)
{
    int points_sextants=p[pl_num].green_sextant*p[pl_num].green_sextant;
    int points_brick=p[pl_num].green_brick*p[pl_num].green_brick;
    int points_gear=p[pl_num].green_gear*p[pl_num].green_gear;
    int points;
    
    points = points_sextants + points_brick + points_gear;
    return points;
}

void choose_wonder(int player_num)
{
    static int v[8]={1,1,1,1,1,1,1};
    char choice;
    printf("Your choises are:\n");
    for (int i=0;i<=6;i++)
    {
        if(i==0 && v[i]==1)
            printf("1-The Colossus of Rhodes\n");
        if(i==1 && v[i]==1)
            printf("2-The Lighthouse of Alexandria\n");
        if(i==2 && v[i]==1)
            printf("3-The Temple of Artemis in Ephesus\n");
        if(i==3 && v[i]==1)
            printf("4-The Hanging Gardens of Babylon\n");
        if(i==4 && v[i]==1)
            printf("5-The Statue of Zeus in Olympia\n");
        if(i==5 && v[i]==1)
            printf("6-The Mausoleum of Halicarnassus\n");
        if(i==6 && v[i]==1)
            printf("7-The Pyramids of Giza\n");
    }
    printf("Press the number assigned to the wonder you want and press Enter\n");
    choice=getchar();
    getchar(); // This second getchar is to get rid of the Enter

    v[choice - '1']=0; // I never check if the wonder I choose is not taken, but I kinda like it this way, rapscalions are allowed to cheat :)   Make sure to change this if needed 
    p[player_num].wonder.id=choice-'0';
    switch (choice)
    {
    case '1': strcpy(p[player_num].wonder.name,"The Colossus of Rhodes"); p[player_num].ore++; break;
    case '2': strcpy(p[player_num].wonder.name,"The Lighthouse of Alexandria"); p[player_num].glass++; break;
    case '3': strcpy(p[player_num].wonder.name,"The Temple of Artemis in Ephesus"); p[player_num].papyrus++; break;
    case '4': strcpy(p[player_num].wonder.name,"The Hanging Gardens of Babylon"); p[player_num].clay++; break;
    case '5': strcpy(p[player_num].wonder.name,"The Statue of Zeus in Olympia"); p[player_num].wood++; break;
    case '6': strcpy(p[player_num].wonder.name,"The Mausoleum of Halicarnassus"); p[player_num].carpet++; break;
    case '7': strcpy(p[player_num].wonder.name,"The Pyramids of Giza"); p[player_num].stone++; break;
    default:
        break;
    }
}

void game_start()
{
    for(int i=0;i<=3;i++)
    {
        p[i].player_number=i;
        p[i].coins=3;
        choose_wonder(i);  //This will give the player their wonder and the resource that they get for the wonder
    }
}
void game_end()
{
    for (int pl_num=0;pl_num<=3;pl_num++)
    {
        printf(BLU "Player %d has %d winning points from blue cards and wonder\n" RESET , pl_num, p[pl_num].win_points);
        printf(GRN "They also have %d sextants, %d gears and %d bricks. That adds up to %d points\n" RESET,
            p[pl_num].green_sextant,p[pl_num].green_gear,p[pl_num].green_brick,add_green(pl_num));
        printf(RED "Also, they got %d from battles\n" RESET, battle(pl_num));
        printf(YEL "And finaly, they have %d coins, that is %d points\n" RESET, p[pl_num].coins,p[pl_num].coins/3);
        printf("That adds up to %d winning points\n\n",p[pl_num].win_points+add_green(pl_num)+battle(pl_num)+p[pl_num].coins/3);
    }
}

int main(int argc, char* argv[])
{
    printf("Welcome to the wonderfull game of 7 wonders! (get it?)\n");

    if(argc!=2)
    {
        printf("There was a problem in the command-line argument part, format is ./execitable deck_destination\n");
        return 0;
    }
    
    FILE* input;
    if( (input=fopen(argv[1],"r")) ==NULL)
    {
        printf("That file was not found\n");
        return 0;
    }

    game_start();  //At some point this will also assign you a wonder, but now just gives everybody their starting coins and their player_number
    //debug_print_wonders();

    char string_cards[80];
    fgets(string_cards,80,input);
    if(strlen(string_cards) != FILE_LEN )
    {
        printf("There is something wrong with the format of the file\n");
        return 0;
    }
    deal_hands(string_cards);  //gives every player a hand

    /*now we need a for-loop for the turns (there are 6 turns)
    This loop will make every player play their card, check if they are able to play it
    later, you should also have the option to work on your wonder*/
    for(int turn_nr=1;turn_nr<=6;turn_nr++)
    {
        printf(RED"The beginging of turn nruber #%d\n\n"RESET, turn_nr);

        for(int player_nr=0;player_nr<=3;player_nr++)
        {
            print_all(p[player_nr]);
            putchar('\n');
            play_card(&p[player_nr]);
        }

        swap_hands();
    }

    game_end();


#if DEBUG 
    print_all(p[0]);
    play_card(p[0]);
    print_all(p[0]);
    swap_hands();

    debug_print_cards();
#endif

    if(fclose(input)!=0)
    {
        printf("There was something wrong with closing the file\n");
    }
    return 0;
}