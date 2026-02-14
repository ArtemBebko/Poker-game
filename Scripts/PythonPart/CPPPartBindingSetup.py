from setuptools import setup, Extension
import pybind11
import os


cpp_files_path = 'C:/Users/Asus/Documents/NULP/OOP Course Work copy/Scripts/Poker/Poker'
#cpp_files_path = 'C:/Users/Asus/Desktop/Second Course/OOP Course Work/Scripts/Poker/Poker'
#cpp_files_path = 'C:/Users/Admin/Desktop/Poker/Poker'


ext_modules = [
    Extension(
        'CPPPartModule',  

        sources = [
            #Poker :
            os.path.join(cpp_files_path, 'Pybind11Bind.cpp'),
            #Cards : 
            os.path.join(cpp_files_path, 'CardsRealization.cpp'),
            #CombinationsDraws :
            os.path.join(cpp_files_path, 'CardCombinationDrawsRealization.cpp'),
            os.path.join(cpp_files_path, 'FiveCardCombinationDrawsRealization.cpp'),
            #Combinations :
            os.path.join(cpp_files_path, 'CardCombinationsRealization.cpp'),
            os.path.join(cpp_files_path, 'FiveCardCombinationsRealization.cpp'),
            os.path.join(cpp_files_path, 'RankCardCombinationsRealization.cpp'),
            #Players :
            os.path.join(cpp_files_path, 'PokerPlayersRealization.cpp'),
            os.path.join(cpp_files_path, 'PokerBotRealization.cpp'),
            os.path.join(cpp_files_path, 'HumanPlayerRealization.cpp'),
            #Diller :
            os.path.join(cpp_files_path, 'DillerRealization.cpp'),
            #PlayersStack :
            os.path.join(cpp_files_path, 'PokerPlayersStackRealization.cpp')
        ], 

        include_dirs =
        [
            pybind11.get_include(),
            os.path.join(cpp_files_path, 'CardsSource'),
            os.path.join(cpp_files_path, 'PokerComponentsSource'),
            os.path.join(cpp_files_path, 'CardCombinationDrawsSource'),
            os.path.join(cpp_files_path, 'CardCombinationsSource'),
            os.path.join(cpp_files_path, 'PokerPlayersSource'),
            os.path.join(cpp_files_path, 'DillerSource'),
            os.path.join(cpp_files_path, 'PokerPlayersStackSource')
        ], 
        
        language='c++', 
    ),
]


setup(
    name='CPPPartModule',
    version='0.1',
    ext_modules=ext_modules
)