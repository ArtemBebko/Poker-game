#Modules
import pygame
import sys
import HumanPlayerUI
import ImageFactories
import TechnicFactories
import CPPPartModule
import PokerImages


#Creating players
human_player_factory = TechnicFactories.HumanPlayerFactory()
human_player = human_player_factory.create_player()
bot_factory = TechnicFactories.BotsFactory()
bots = bot_factory.create_bots()

#Initializing players stack
players_stack = CPPPartModule.PokerPlayersStack()
players_stack.GetController().Push(human_player)
for bot in bots:
    players_stack.GetController().Push(bot)

#Images afctories
player_image_factory = ImageFactories.PlayerImageFactory()
card_image_factory = ImageFactories.CardImageFactory()
chip_image_factory = ImageFactories.ChipImageFactory()
player_action_image_factory = ImageFactories.PlayerActionImageFactory()

#Creating images
player_ui = HumanPlayerUI.UI((100,650))
table_image = PokerImages.PokerTableImage((100,100))
players_images = player_image_factory.create_images(players_stack, [(150, 540), (400, 540), (650, 540), (900, 540), (1150, 540)])
diller_image = PokerImages.DillerImage((650, 150))
winner_title = PokerImages.WinnerTitleImage((100,350))
player_cards_images = []
closed_cards_images = []
cards_on_table_images = []
player_action_images = []
chips_images = []

#Human player variables
is_human_player_turn = False
is_human_player_done_action = False

#Game components variables
diller = CPPPartModule.Diller()
current_stage = CPPPartModule.PokerStage.PreFlop

#Players stack variables
current_element = players_stack.GetInfo().GetTop()

#Stage variables
is_can_move_to_next_stage = False
is_need_to_do_prestage_operations = True

#Stage process variables
last_suitable_player = None
is_all_players_have_same_bet = True
highest_bet = 0
current_bet = 0
current_player_index = 0

#Game settings variables
FPS = 60
clock = pygame.time.Clock()

#Screen settings variables
SCREEN_WIDTH = 1400
SCREEN_HEIGHT = 800
game_screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT))

#Game loop variables
is_game_runing = True

#Player input variables
font = pygame.font.Font(None, 35)
player_input_text_color = (0, 0, 0)
player_input_text = ""
is_human_player_inputting = False
is_human_player_do_betting = False
is_human_player_do_raising = False

#Final variables
is_winner_choosed = False

#Functions
def process_player_doing_action(player):
    
    player.DoAction(
        last_suitable_player,
        diller.GetCardsOnTable().GetInfo().GetCardsOnTable(),
        current_stage,
        diller.GetBank().GetInfo().GetMoney()
    )

def reset_players_before_next_stage(players_stack):
    current_stack_element = players_stack.GetInfo().GetTop()

    while current_stack_element is not None:
        current_stack_element.player.ResetBeforeNextStage()
        current_stack_element = current_stack_element.next

def reset_players_before_next_round(players_stack):
    current_stack_element = players_stack.GetInfo().GetTop()

    while current_stack_element is not None:
        current_stack_element.player.ResetBeforeNextRound()
        current_stack_element = current_stack_element.next

def start_stage():
    global current_element, last_suitable_player, current_bet, highest_bet
    global is_can_move_to_next_stage, is_all_players_have_same_bet
    global is_human_player_turn, is_human_player_done_action, current_player_index

    if current_element is None:
        if is_all_players_have_same_bet:
            highest_bet = 0
            last_suitable_player = None
            is_can_move_to_next_stage = True

        reset_action_images()
        current_element = players_stack.GetInfo().GetTop()
        is_all_players_have_same_bet = True
        current_player_index = 0
        return 
    
    elif current_element is not None:
        current_player = current_element.player
        current_bet = current_player.GetMoney().GetInfo().GetBet()
        current_player_type = current_player.GetConfig().GetInfo().GetType()
        
        if(current_player.GetConfig().GetInfo().GetAction() != CPPPartModule.PokerPlayerActionType.Fold):
            if(current_player_type == CPPPartModule.PokerPlayerType.Human):
                if(current_bet < highest_bet or current_player.GetConfig().GetInfo().GetAction() == CPPPartModule.PokerPlayerActionType.Nothing):
                    if(is_human_player_turn == True):
                        if(is_human_player_done_action == False):
                            return
                        elif(is_human_player_done_action == True):
                            is_human_player_turn = False
                           
                    elif(is_human_player_turn == False):
                        is_human_player_turn = True
                        is_human_player_done_action = False
                        return
                
                elif(current_bet >= highest_bet):
                    process_player_doing_action(current_player)
                    
                    if(current_bet > highest_bet):
                        last_suitable_player = current_player
                        highest_bet = current_bet
                        is_all_players_have_same_bet = False
                    
                is_human_player_turn = False
            
            elif(current_player_type == CPPPartModule.PokerPlayerType.Bot):
                if(current_bet < highest_bet or current_player.GetConfig().GetInfo().GetAction() == CPPPartModule.PokerPlayerActionType.Nothing):
                    process_player_doing_action(current_player)
                    current_bet = current_player.GetMoney().GetInfo().GetBet()
                    try_to_put_bet(current_bet)
               
                current_bet = current_player.GetMoney().GetInfo().GetBet()
                
                if(current_bet > highest_bet):
                    last_suitable_player = current_player
                    highest_bet = current_bet
                    is_all_players_have_same_bet = False
                      
        player_action_image = player_action_image_factory.create_image(players_images[current_player_index].get_action_position(), current_player.GetConfig().GetInfo().GetAction())
        player_action_images.append(player_action_image)    
        current_player_index+=1
        current_element = current_element.next    

def render_moving_images(images, screen, delta_time):
    for image in images:
        if not image.is_in_target_position():
            image.move_to_target_position(delta_time)

        image.draw_on(screen)

def reset_action_images():
    global player_action_images  
    image_index = 0
    while image_index < len(player_action_images):
        if player_action_images[image_index].get_action_value() != CPPPartModule.PokerPlayerActionType.Fold:
            player_action_images.pop(image_index)
        else:
            image_index += 1
            
def try_to_put_bet(bet):
    global chips_images
    if bet > 0:
        chip_image = chip_image_factory.create_image(bet, players_images[current_player_index].get_position())
        chip_image.set_target_position(table_image.get_chips_position())
        chips_images.append(chip_image)

def move_to_the_next_stage(next_stage):
    global diller, players_stack, current_stage, table_image
    diller.GetBank().GetController().GatherMoney(players_stack)
    table_image.set_bank_text(diller.GetBank().GetInfo().GetMoney())
    current_stage = next_stage
    reset_players_before_next_stage(players_stack)

def give_cards_for_players():
    global diller, player_cards_images

    diller.GetDeck().GetController().ShuffleCards()
    diller.GetDeck().GetController().GiveCardsF(players_stack)

    current_stack_element = players_stack.GetInfo().GetTop()
    current_player_image_index = 0

    while current_stack_element is not None:
        cards = current_stack_element.player.GetCards().GetInfo().GetCards()
    
        card_images_start_position = diller_image.get_cards_position()
        
        card_image1 = card_image_factory.create_image(cards[0], card_images_start_position)
        card_image2 = card_image_factory.create_image(cards[1], card_images_start_position)

        
        if(current_stack_element.player.GetConfig().GetInfo().GetType() == CPPPartModule.PokerPlayerType.Bot):
           card_image1.change_side()
           card_image2.change_side()
           closed_cards_images.append(card_image1)
           closed_cards_images.append(card_image2)
        
        card_image1.set_target_position(players_images[current_player_image_index].get_left_card_position())
        card_image2.set_target_position(players_images[current_player_image_index].get_right_card_position())

        player_cards_images.append(card_image1)
        player_cards_images.append(card_image2)

        current_stack_element = current_stack_element.next
        current_player_image_index += 1

def open_cards_on_table(current_stage):
    global diller, cards_on_table_images

    diller.GetCardsOnTable().GetController().OpenCards(current_stage)
    positions = table_image.get_cards_positions()

    if current_stage == CPPPartModule.Flop:
        cards = diller.GetCardsOnTable().GetInfo().GetCardsOnTable()[:3]
        for i in range(3):
            card_image = card_image_factory.create_image(cards[i], diller_image.get_cards_position())
            card_image.set_target_position(positions[i])
            cards_on_table_images.append(card_image)
    else:
        card = diller.GetCardsOnTable().GetInfo().GetLastCardOnTable()
        position = positions[len(cards_on_table_images)] 
        card_image = card_image_factory.create_image(card, diller_image.get_cards_position())
        card_image.set_target_position(position)
        cards_on_table_images.append(card_image)
    
def end_game():
    global players_stack

    reset_players_before_next_round(players_stack)
    #players_stack.GetController().Clear()
    pygame.quit()
    sys.exit()

def open_closed_cards():
    global closed_cards_images
    
    for card_image in closed_cards_images:
        card_image.change_side()

def choose_winner():
    global is_winner_choosed, winner_title
    
    current_stack_element = players_stack.GetInfo().GetTop()
    winner = current_stack_element
    
    while(current_stack_element is not None):
        if(current_stack_element.player.GetConfig().GetInfo().GetAction() != CPPPartModule.PokerPlayerActionType.Fold):
        
            current_combination_type = (int)(current_stack_element.player.GetCombinationsInfo().GetCombination().GetInfo().GetType()) 
            winner_combination_type = (int)(winner.player.GetCombinationsInfo().GetCombination().GetInfo().GetType()) 
            
            if(current_combination_type == winner_combination_type):
            
                current_combination_strangth = current_stack_element.player.GetCombinationsInfo().GetCombination().GetInfo().GetStrength()
                winner_combination_strangth = winner.player.GetCombinationsInfo().GetCombination().GetInfo().GetStrength()
        
                if(current_combination_strangth > winner_combination_strangth):
                    winner = current_stack_element
            
            if(winner_combination_type < current_combination_type):
                winner = current_stack_element
            
        current_stack_element = current_stack_element.next
        
    winner_title.set_winner_name(winner.player.GetConfig().GetInfo().GetName())    
    is_winner_choosed = True    

def try_to_handle_all_players_have_zero():
    global current_stage
    
    current_stack_element = players_stack.GetInfo().GetTop()
    is_all_players_have_zero_money = True
    
    while current_stack_element is not None:
        if(current_stack_element.player.GetMoney().GetInfo().GetBalance() != 0):
            is_all_players_have_zero_money = False
            break
        
        current_stack_element = current_stack_element.next
        
    if(is_all_players_have_zero_money == True):
        if(current_stage == CPPPartModule.PokerStage.Tern):
            open_cards_on_table(CPPPartModule.PokerStage.Tern)
            open_cards_on_table(CPPPartModule.PokerStage.River)
        elif(current_stage == CPPPartModule.PokerStage.River):
            open_cards_on_table(CPPPartModule.PokerStage.River)
            
        current_stage = CPPPartModule.PokerStage.Final
        

#Pygame initialization
pygame.init()

#Game loop :
while is_game_runing:
    
    #Delta time calculating
    delta_time = clock.tick(FPS) / 1000.0 

    #Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            is_game_runing = False

        if is_human_player_turn and not is_human_player_done_action:
            if event.type == pygame.KEYDOWN:
                if event.key == pygame.K_s and not is_human_player_inputting and current_element.player.GetMoney().GetInfo().GetBalance() > 0 and last_suitable_player is None:
                    is_human_player_inputting = True  
                    player_input_text = "" 
                    is_human_player_do_betting = True
                    continue
                elif is_human_player_inputting and is_human_player_do_betting == True:
                    if event.key == pygame.K_RETURN:
                        bet = int(player_input_text)
                        if bet <= current_element.player.GetMoney().GetInfo().GetBalance() and bet > 0:
                            current_element.player.GetMoney().GetController().SetBet(bet)
                            current_element.player.GetConfig().GetController().SetAction(CPPPartModule.PokerPlayerActionType.Call)
                            is_human_player_inputting = False 
                            is_human_player_done_action = True
                            is_human_player_do_betting = False
                            try_to_put_bet(bet)
                        
                        player_input_text = ""  
                        
                    elif event.key == pygame.K_BACKSPACE:  
                        player_input_text = player_input_text[:-1]  
                    else:
                        player_input_text += event.unicode
                    
                    continue

                elif event.key == pygame.K_h and not is_human_player_inputting and current_element.player.GetMoney().GetInfo().GetBalance() > last_suitable_player.GetMoney().GetInfo().GetBet():
                    is_human_player_inputting = True  
                    player_input_text = "" 
                    is_human_player_do_raising = True
                    continue
                elif is_human_player_inputting and is_human_player_do_raising == True:
                    if event.key == pygame.K_RETURN:
                        bet = int(player_input_text)
                        
                        if(bet < current_element.player.GetMoney().GetInfo().GetBalance()):
                            previous_bet = last_suitable_player.GetMoney().GetInfo().GetBet()
                        
                            if bet > previous_bet:
                                current_element.player.GetMoney().GetController().SetBet(bet)
                                current_element.player.GetConfig().GetController().SetAction(CPPPartModule.PokerPlayerActionType.Raise)
                                is_human_player_inputting = False 
                                is_human_player_done_action = True
                                try_to_put_bet(bet)
                                is_human_player_do_raising = False
                        
                        player_input_text = ""  
                        
                    elif event.key == pygame.K_BACKSPACE:  
                        player_input_text = player_input_text[:-1]  
                    else:
                        player_input_text += event.unicode
                    
                    continue
                    
                elif event.key == pygame.K_a and last_suitable_player is not None and current_element.player.GetMoney().GetInfo().GetBalance() > 0:
                    is_human_player_done_action = True                    
                    current_element.player.Call(last_suitable_player)
                    try_to_put_bet(current_element.player.GetMoney().GetInfo().GetBet())
                elif event.key == pygame.K_f and (last_suitable_player is None or last_suitable_player.GetConfig().GetInfo().GetAction() == CPPPartModule.PokerPlayerActionType.Check):
                    is_human_player_done_action = True
                    current_element.player.Check()
                elif event.key == pygame.K_d:
                    is_human_player_done_action = True
                    current_element.player.AllIn()
                    try_to_put_bet(current_element.player.GetMoney().GetInfo().GetBet())
                elif event.key == pygame.K_g:
                    is_human_player_done_action = True
                    current_element.player.Fold()

    #Screen rendering
    game_screen.fill((255, 255, 255))
    
    #Table rendering
    table_image.draw_on(game_screen)

    #Diller rendering
    diller_image.draw_on(game_screen)

    #Players rendering
    for player_image in players_images:
        player_image.draw_on(game_screen)

    #Player actions rendering
    for player_action_image in player_action_images:
        player_action_image.draw_on(game_screen)

    #Player cards rendering
    render_moving_images(player_cards_images, game_screen, delta_time)

    #Chips rendering
    render_moving_images(chips_images, game_screen, delta_time)

    #Table cards rendering
    render_moving_images(cards_on_table_images, game_screen, delta_time)

    #Player ui rendering
    if(is_human_player_turn):
        player_ui.draw_on(game_screen)
    
    #Player input rendering
    if is_human_player_inputting:
        text_surface = font.render(player_input_text, True, player_input_text_color)
        game_screen.blit(text_surface, (players_images[current_player_index].get_position().x+25, players_images[current_player_index].get_position().y-50))

    #Winner title rendering
    if(is_winner_choosed == True):
        winner_title.draw_on(game_screen)

    #Final
    if(current_stage == CPPPartModule.PokerStage.Final):
        if(is_need_to_do_prestage_operations == True):
            open_closed_cards()
            choose_winner()
            is_need_to_do_prestage_operations = False
    
    #River
    elif (current_stage == CPPPartModule.PokerStage.River):
        if(is_need_to_do_prestage_operations):
            open_cards_on_table(current_stage)
            is_need_to_do_prestage_operations = False
        
        start_stage()

        if(is_can_move_to_next_stage):
            is_can_move_to_next_stage = False
            is_need_to_do_prestage_operations = True
            current_stage = CPPPartModule.PokerStage.Final
            
    #Tern
    elif (current_stage == CPPPartModule.PokerStage.Tern):
        if(is_need_to_do_prestage_operations):
            open_cards_on_table(current_stage)
            is_need_to_do_prestage_operations = False
        
        start_stage()

        if(is_can_move_to_next_stage):
            move_to_the_next_stage(CPPPartModule.PokerStage.River)
            try_to_handle_all_players_have_zero()
            is_need_to_do_prestage_operations = True
            is_can_move_to_next_stage = False
    
    #Flop
    elif (current_stage == CPPPartModule.PokerStage.Flop):
        if(is_need_to_do_prestage_operations):
            open_cards_on_table(current_stage)
            is_need_to_do_prestage_operations = False
        
        start_stage()
        
        if(is_can_move_to_next_stage):
            move_to_the_next_stage(CPPPartModule.PokerStage.Tern)
            try_to_handle_all_players_have_zero()
            is_need_to_do_prestage_operations = True
            is_can_move_to_next_stage = False
    
    #PreFlop
    elif (current_stage == CPPPartModule.PokerStage.PreFlop):
        if(is_need_to_do_prestage_operations):
            give_cards_for_players()
            is_need_to_do_prestage_operations = False

        start_stage()

        if(is_can_move_to_next_stage):
            move_to_the_next_stage(CPPPartModule.PokerStage.Flop)
            is_need_to_do_prestage_operations = True
            is_can_move_to_next_stage = False

    #Screen updating
    pygame.display.flip()

#Quit the game
end_game()