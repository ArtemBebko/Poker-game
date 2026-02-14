import pygame
import CPPPartModule

#Card size
CARD_WIDTH = 50
CARD_HEIGHT = 100

#Table size
TABLE_WIDTH = 1200
TABLE_HEIGHT = 650

#Player action size
ACTION_WIDTH = 75
ACTION_HEIGHT = 50

#Chip size
CHIP_WIDTH = 30
CHIP_HEIGHT = 30

#Player size
PLAYER_WIDTH = 100
PLAYER_HEIGHT = 100

class CardImage:
    def __init__(self, card, current_position):
        self.__rank_text = str(card.GetInfo().GetRank()) 
        self.__suit_text = card.GetInfo().GetSuit().name  
        self.__current_side_image_of_card = "front"
        self.__current_position = pygame.Vector2(current_position)
        self.__target_position = pygame.Vector2()
        
        #self.__back_image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/CardBack.png")
        #self.__front_image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/CardForward.png")

        self.__back_image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/CardBack.png")
        self.__front_image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/CardForward.png")


        self.__back_image = pygame.transform.scale(self.__back_image, (CARD_WIDTH, CARD_HEIGHT))
        self.__front_image = pygame.transform.scale(self.__front_image, (CARD_WIDTH, CARD_HEIGHT))

        self.__add_text_to_front_image()

    def __add_text_to_front_image(self):
        font = pygame.font.Font(None, 20)  
        
        rank_surface = font.render(self.__rank_text, True, (0, 0, 0))  
        suit_surface = font.render(self.__suit_text, True, (0, 0, 0)) 

        rank_rect = rank_surface.get_rect(topleft=(10, 10))
        suit_rect = suit_surface.get_rect(center=(CARD_WIDTH // 2, CARD_HEIGHT // 2)) 

        self.__front_image.blit(rank_surface, rank_rect)
        self.__front_image.blit(suit_surface, suit_rect)

    def draw_on(self, screen):
        if self.__current_side_image_of_card == "front":
            screen.blit(self.__front_image, self.__current_position)
        elif self.__current_side_image_of_card == "back":
            screen.blit(self.__back_image, self.__current_position)

    def change_side(self):
        if self.__current_side_image_of_card == "front":
            self.__current_side_image_of_card = "back"
        elif self.__current_side_image_of_card == "back":
            self.__current_side_image_of_card = "front"

    def set_target_position(self, position):
        self.__target_position = pygame.Vector2(position)

    def get_current_side_image(self):
        return self.__current_side_image_of_card

    def move_to_target_position(self, delta_time):
        speed = 200

        if not self.is_in_target_position():
            direction = self.__target_position - self.__current_position
            direction_length = direction.length()
            if direction_length > 0:
                direction = direction.normalize()
            self.__current_position += direction * speed * delta_time
        else:
            self.__current_position = self.__target_position
    
    def is_in_target_position(self):
        max_distance = 3
        return self.__current_position.distance_to(self.__target_position) < max_distance

class PokerTableImage:
    def __init__(self, position):
        self.__position = position
        
        #self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/Table.png")  
        self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/Table.png")  
        self.__image = pygame.transform.scale(self.__image, (TABLE_WIDTH, TABLE_HEIGHT))          
        
        pygame.font.init()
        self.__bank_text_font = pygame.font.Font(None, 32)
        self.__bank_text = "0"

    def draw_on(self, screen):
        screen.blit(self.__image, self.__position)
        
        text = "bank: " + self.__bank_text
        bank_text_surface = self.__bank_text_font.render(text, True, (0, 0, 0))
    
        chips_x, chips_y = self.get_chips_position()
        screen.blit(bank_text_surface, (chips_x,chips_y+50))
    
    def get_cards_positions(self):
        cards_count = 5
        x_step = TABLE_WIDTH // (cards_count + 1)
        y = TABLE_HEIGHT // 2.15
        return [(x_step * (i + 1), y) for i in range(cards_count)]

    def get_chips_position(self):
        x =  self.__position[0] + (TABLE_WIDTH // 2)
        y = TABLE_HEIGHT // 1.6
        return (x, y)

    def set_bank_text(self, bank):
        self.__bank_text = str(bank)

class ChipImage:
    def __init__(self, bet, current_position):
        self.__current_position = pygame.Vector2(current_position)
        self.__target_position = pygame.Vector2()
        self.__bet = str(bet)  
        self.__bet_text = pygame.font.Font(None, 28)  

        #self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/Chip.png")  
        self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/Chip.png")  
        self.__image = pygame.transform.scale(self.__image, (CHIP_WIDTH, CHIP_HEIGHT))  

        self.__surface = pygame.Surface((CHIP_WIDTH, CARD_HEIGHT), pygame.SRCALPHA)
        self.__add_bet_text_to_image()

    def __add_bet_text_to_image(self):
        bet_text = f"{self.__bet}"
        bet_surface = self.__bet_text.render(bet_text, True, (255, 255, 255))
        bet_rect = bet_surface.get_rect(center=(CHIP_WIDTH // 2, CHIP_HEIGHT // 2))
        self.__surface.blit(self.__image, (0, 0))  
        self.__surface.blit(bet_surface, bet_rect.topleft)  

    def draw_on(self, screen):
        screen.blit(self.__surface, self.__current_position)

    def set_target_position(self, target_position):
        self.__target_position = pygame.Vector2(target_position)

    def move_to_target_position(self, delta_time):
        speed = 200

        if not self.is_in_target_position():
            direction = self.__target_position - self.__current_position
            direction_length = direction.length()
            if direction_length > 0:
                direction = direction.normalize()
            self.__current_position += direction * speed * delta_time
        else:
            self.__current_position = self.__target_position

    def is_in_target_position(self):
        return self.__current_position.distance_to(self.__target_position) < 2

class PlayerImage:
    def __init__(self, player, position):
        self.__player_name = player.GetConfig().GetInfo().GetName()  
        self.__position = pygame.Vector2(position)  

        #self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/Player.png")
        self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/Player.png")
        self.__image = pygame.transform.scale(self.__image, (PLAYER_WIDTH, PLAYER_HEIGHT))
    
        self.__surface = pygame.Surface((PLAYER_WIDTH, PLAYER_HEIGHT), pygame.SRCALPHA)
        
        self.__add_name_text_to_image()

    def __add_name_text_to_image(self):
        font = pygame.font.Font(None, 20)  
        name_surface = font.render(self.__player_name, True, (0, 0, 0))  
        name_rect = name_surface.get_rect(center=(PLAYER_WIDTH // 2, PLAYER_HEIGHT - 20))
        
        self.__surface.blit(self.__image, (0, 0))
        self.__surface.blit(name_surface, name_rect.topleft)

    def draw_on(self, screen):
        screen.blit(self.__surface, self.__position)

    def get_left_card_position(self):
        position = (PLAYER_WIDTH - CARD_WIDTH) // 2
        return pygame.Vector2(self.__position.x - position, self.__position.y)

    def get_right_card_position(self):
        position = (PLAYER_WIDTH + CARD_WIDTH) // 2
        return pygame.Vector2(self.__position.x + position, self.__position.y)

    def get_position(self):
        return self.__position
    
    def get_action_position(self):
        y = -PLAYER_HEIGHT // 2
        return pygame.Vector2(self.__position.x, self.__position.y + y)
    
class PlayerActionImage:
    def __init__(self, position, action):
        self.__position = position
        self.__action = action
        
        # if(self.__action == CPPPartModule.PokerPlayerActionType.Fold):
        #     self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/Fold.png")  
        # elif(action == CPPPartModule.PokerPlayerActionType.Call):
        #     self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/Call.png") 
        # elif(action == CPPPartModule.PokerPlayerActionType.Check):
        #     self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/Check.png") 
        # elif(action == CPPPartModule.PokerPlayerActionType.AllIn):
        #     self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/All In.png") 
        # elif(action == CPPPartModule.PokerPlayerActionType.Raise):
        #     self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/Raise.png") 
        
        if(self.__action == CPPPartModule.PokerPlayerActionType.Fold):
            self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/Fold.png")  
        elif(action == CPPPartModule.PokerPlayerActionType.Call):
            self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/Call.png") 
        elif(action == CPPPartModule.PokerPlayerActionType.Check):
            self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/Check.png") 
        elif(action == CPPPartModule.PokerPlayerActionType.AllIn):
            self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/All In.png") 
        elif(action == CPPPartModule.PokerPlayerActionType.Raise):
            self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/Raise.png") 

        self.__image = pygame.transform.scale(self.__image, (ACTION_WIDTH, ACTION_HEIGHT))          
        
    def draw_on(self, screen):
        screen.blit(self.__image, self.__position)
        
    def get_action_value(self):
        return self.__action
        
class DillerImage:
    def __init__(self, position):
        self.__position = pygame.Vector2(position)  

        # self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/Player.png")
        self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/Player.png")
        self.__image = pygame.transform.scale(self.__image, (PLAYER_WIDTH, PLAYER_HEIGHT))
    
        self.__surface = pygame.Surface((PLAYER_WIDTH, PLAYER_HEIGHT), pygame.SRCALPHA)
        
        self.__add_name_text_to_image()

    def __add_name_text_to_image(self):
        font = pygame.font.Font(None, 20)  
        name_surface = font.render("Diller", True, (0, 0, 0))  
        name_rect = name_surface.get_rect(center=(PLAYER_WIDTH // 2, PLAYER_HEIGHT - 20))
        
        self.__surface.blit(self.__image, (0, 0))
        self.__surface.blit(name_surface, name_rect.topleft)

    def draw_on(self, screen):
        screen.blit(self.__surface, self.__position)

    def get_cards_position(self):
        return self.__position
    
class WinnerTitleImage:
    
    def __init__(self, position):
        self.__position = pygame.Vector2(position)  
        self.__winner_name = ""
        
        # self.__image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/Winner title background.png")
        self.__image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/Winner title background.png")
        self.__image = pygame.transform.scale(self.__image, (TABLE_WIDTH, PLAYER_HEIGHT*2))
        self.__surface = pygame.Surface((TABLE_WIDTH, PLAYER_HEIGHT*2), pygame.SRCALPHA)

    def __add_winner_name_to_image(self):
        font = pygame.font.Font(None, 80)  
        text = f"Winner - {self.__winner_name}!"  
        name_surface = font.render(text, True, (0, 0, 0))  
        name_rect = name_surface.get_rect(center=(TABLE_WIDTH // 2, PLAYER_HEIGHT)) 
        
        self.__surface.blit(self.__image, (0, 0))
        self.__surface.blit(name_surface, name_rect.topleft)

    def draw_on(self, screen):
        screen.blit(self.__surface, self.__position)
    
    def set_winner_name(self, winner_name):
        self.__winner_name = str(winner_name)
        self.__add_winner_name_to_image()