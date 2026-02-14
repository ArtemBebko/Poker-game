class Debugger:
    
    @staticmethod
    def __show_player_info(poker_player):
        if(poker_player is not None):
            print(f"{poker_player.GetConfig().GetInfo().GetName()}, action : {poker_player.GetConfig().GetInfo().GetAction().name},  bet : {poker_player.GetMoney().GetInfo().GetBet()}, combination : {poker_player.GetCombinationsInfo().GetCombination()}, draw : {poker_player.GetCombinationsInfo().GetCombinationDraw()}, money : {poker_player.GetMoney().GetInfo().GetBalance()}")

    @staticmethod
    def show_players(players_stack):
        current_stack_element = players_stack.GetInfo().GetTop()
        
        while(current_stack_element is not None):
            Debugger.__show_player_info(current_stack_element.player)
            current_stack_element = current_stack_element.next