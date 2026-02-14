import pygame


class UI:
    WIDTH = 1200
    HEIGHT = 200

    def __init__(self, position):
        self.__position = position
        
        #self.__controll_panel_image = pygame.image.load("C:/Users/Asus/Desktop/Second Course/OOP Course Work/Images/GamePlayerUI.png")  
        self.__controll_panel_image = pygame.image.load("C:/Users/Asus/Documents/NULP/OOP Course Work copy/Images/GamePlayerUI.png")  
        self.__controll_panel_image = pygame.transform.scale(self.__controll_panel_image, (self.WIDTH, self.HEIGHT))          

    def draw_on(self, screen):
        screen.blit(self.__controll_panel_image, self.__position)