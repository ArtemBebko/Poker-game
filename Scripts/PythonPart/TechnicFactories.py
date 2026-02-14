import CPPPartModule


class HumanPlayerFactory:
    
    def __init__(self):
        pass 

    def create_player(self):
        print("Введення для гравця : ")
        name = input("Введіть ім'я : ")
        money = int(input("Введіть к-сть грошей : "))  
        p_type = CPPPartModule.PokerPlayerType.Human  

        human_player = CPPPartModule.HumanPlayer(p_type, money, name)
        return human_player

class BotsFactory:
    
    def __init__(self):
        pass

    def __create_bot(self):
        name = input("Введіть ім'я бота : ")
        money = int(input("Введіть кількість грошей бота : "))
        default_bet = int(input("Введіть стандартну ставку : "))
        b_type = CPPPartModule.PokerPlayerType.Bot
    
        bot = CPPPartModule.PokerBot(b_type, money, name, default_bet)
        return bot

    def create_bots(self):
        bots_amount = 5
        bots = []

        while(bots_amount > 4):
            bots_amount = int(input("Введіть кількість ботів (не більше 4): "))
            if(bots_amount > 4):
                continue

            for i in range(bots_amount):
                print(f"\nВведення для бота {i+1}:")
                bot = self.__create_bot()
                bots.append(bot)
    
        return bots