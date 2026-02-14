import PokerImages


class PlayerImageFactory:

    def __init__(self):
        pass

    def create_images(self, players_stack, images_positions):
        images = []  
        current_image_position_index = 0
        current_element = players_stack.GetInfo().GetTop()

        while current_element is not None:
            player = current_element.player
            player_image = PokerImages.PlayerImage(player, images_positions[current_image_position_index])  
            images.append(player_image)  
            current_element = current_element.next
            current_image_position_index += 1

        return images

class CardImageFactory:
    
    def __init__(self):
        pass

    def create_image(self, card, position):
        return PokerImages.CardImage(card,position)

class ChipImageFactory:

    def __init__(self):
        pass

    def create_image(self, bet, position):
        return PokerImages.ChipImage(bet, position)
    
class PlayerActionImageFactory:
    
    def __init__(self):
        pass
    
    def create_image(self, position, action):
        return PokerImages.PlayerActionImage(position,action)