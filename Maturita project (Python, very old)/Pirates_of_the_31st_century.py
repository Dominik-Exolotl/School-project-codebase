from typing import List, Tuple
from tkinter import Tk, ttk, Canvas, Frame, Label, Menu, Event, Button, Text, DISABLED, NORMAL, filedialog, Toplevel
from turtle import RawTurtle, TurtleScreen, addshape
from random import randint
from time import time
from Buildings import Building, Upgrade, Building1model, Building2model, Building3model, Building4model
"""
vlastnosti na uložení:
    - total_currenyint
    - gamemode_int
    - building_list
    - building strength upgrades
    - building range upgrades
    - clicking range upgrades
zpracování:
    při spuštění / načtení se prvně do currency_int i do total_currency_int načte
    total_currency_int a potom se z jednoduše provede všechen nákup budov
    (ve kterém budou místo eventu zadány souřadnice) a nákup vylepšení. Nakonec
    se načtou nezásadní data, jako je gamemode, čas, 
"""

class ClickerGame:
    def __init__(self) -> None:
        self.click_strength = 1
        self.click_strength_percent = 0
        self.click_range = 20
        self.currency_int = 0
        self.total_currency_int = 0
        self.start_time = time()
        self.speed = 1 
        self.a = 0
        self.b = 0
        self.gamemode_int = 0
        self.merchant = None
        self.building_list: List[Building] = []
        self.upgrade_list: List[Upgrade] = []

        self.Building1 = Building("Cruiser", Building1model, 10, 1, 15)
        self.Building2 = Building("Fighter ship", Building2model, 20, 15, 100)
        self.Building3 = Building("Battleship", Building3model, 25, 100, 1100)
        self.Building4 = Building("Warstation", Building4model, 40, 1100, 12000)
        
        self.Upgrade1 = Upgrade("Hand of the pirates", 500)
        self.Upgrade2 = Upgrade("Cruiser strength 1", 100, self.Building1)
        self.Upgrade3 = Upgrade("Fighter strength 1", 1000, self.Building2)
        self.Upgrade4 = Upgrade("Battleship strength 1", 11000, self.Building3)
        self.Upgrade5 = Upgrade("Warstation strength 1", 120000, self.Building4)
        self.Upgrade6 = Upgrade("Range size 1", 1500)
        
        self.constructor()
        

        
    def constructor(self):
        self.window = Tk()
        self.window.geometry("1000x620")
        self.window.configure(background = "#323232")
        self.window.title("Pirates of the 31st century")

        self.canvas = Canvas(self.window, width = 700, height = 600,
                highlightbackground = "#4b4b4b") # to be added: background image
        self.canvas.grid(row = 1, column = 1, padx = 10, pady = 10, sticky = "w")

        self.turtlescreen = TurtleScreen(self.canvas)
        self.turtlescreen.bgpic("Images/istockphoto_space_background.gif")# to be added: background image (through bgpic)
        self.canvas.bind("<Button-1>", lambda event: self.canvas_click(event))
        self.turtlescreen.addshape("Images/Cruiser_sprite.gif")
        self.turtlescreen.addshape("Images/Fighter_ship_sprite.gif")
        self.turtlescreen.addshape("Images/Battleship_sprite.gif")
        self.turtlescreen.addshape("Images/Warstation_sprite.gif")
        
        self.turtlescreen.addshape("Images/Merchant_sprite_up.gif")
        self.turtlescreen.addshape("Images/Merchant_sprite_down.gif")
        self.turtlescreen.addshape("Images/Merchant_sprite_left.gif")
        self.turtlescreen.addshape("Images/Merchant_sprite_right.gif")
        self.turtlescreen.addshape("Images/Merchant_sprite_up_left.gif")
        self.turtlescreen.addshape("Images/Merchant_sprite_up_right.gif")
        self.turtlescreen.addshape("Images/Merchant_sprite_down_left.gif")
        self.turtlescreen.addshape("Images/Merchant_sprite_down_right.gif")

        self.topframe = Frame(self.window, width = 300, height = 600,
                         background = "#3c3c3c", highlightthickness = 2,
                         highlightbackground = "#4b4b4b")
        self.topframe.grid(row = 1, column = 2, columnspan = 2, padx = 10, pady = 10, sticky = "nesw")
        self.currency_label = Label(self.topframe, background = "#3c3c3c",
                                   text = "Currency:", font = ("", 20),
                                   fg = "light gray")
        self.currency_label.grid(row = 1, column = 1, columnspan = 3,
                                sticky = "w")
        self.currency_label2 = Label(self.topframe, background = "#3c3c3c", text = self.round_a_number(self.currency_int),
                               font = ("", 20), fg = "light gray")
        self.currency_label2.grid(row = 1, column = 4, columnspan = 3, sticky = "e") # spravit zarovnání - přidat všude jinde columnspan

        self.gamemode = Frame(self.topframe, bg = "#3c3c3c")
        self.buildings = Frame(self.topframe, bg = "#3c3c3c")
        self.upgrades = Frame(self.topframe,  bg = "#3c3c3c")
        self.stats = Frame(self.topframe, bg = "#3c3c3c")

        self.half_speed_button = Button(self.topframe, background = "#282828", width = 5,#to be added: may be entirely removed, or changed to double and half
                           text = "Slower", fg = "light gray",
                           command = lambda choice = 3: self.play_pause(choice))
        self.half_speed_button.grid(row = 2, column = 1, columnspan = 2, sticky = "e")

        self.pause_button = Button(self.topframe, background = "#282828", width = 5, text = "Pause",
                             fg = "light gray",
                             command = lambda choice = 2: self.play_pause(choice))
        
        self.play_button = Button(self.topframe, background = "#282828",
                                 width = 5, text = "Play", fg = "light gray",
                                 command = lambda choice = 1: \
                                                     self.play_pause(choice))
        self.play_button.grid(row = 2, column = 3, columnspan = 2)

        self.double_speed_button = Button(self.topframe, background = "#282828", width = 5,
                                 text = "Faster", fg = "light gray",
                                 command = lambda choice = 4: self.play_pause(choice))
        self.double_speed_button.grid(row = 2, column = 5, columnspan = 2, sticky = "w")


        self.save_button = Button(self.topframe, background = "#282828", width = 10,
                            text = "Save", fg = "light gray", command = self.save) # to be added: saving function
        self.save_button.grid(row = 3, column = 1, columnspan = 2)

        self.load_button = Button(self.topframe, background = "#282828", width = 10,
                            text = "Load", fg = "light gray", command = lambda file = "": self.load(file)) # to be added: loading function
        self.load_button.grid(row = 3, column = 3, columnspan = 2)

        self.stats_button = Button(self.topframe, background = "#282828", width = 10,
                            text = "Stats", fg = "light gray", command = lambda: self.set_frame(self.stats))
        self.stats_button.grid(row = 3, column = 5, columnspan = 2)

        self.buildings_button = Button(self.topframe, background = "#282828", width = 10,
                                 text = "Buildings", fg = "light gray", command = lambda: self.set_frame(self.buildings))
        self.buildings_button.grid(row = 4, column = 1, columnspan = 2)

        self.upgrades_button = Button(self.topframe, background = "#282828", width = 10,
                                text = "Upgrades", fg = "light gray", command = lambda: self.set_frame(self.upgrades))
        self.upgrades_button.grid(row = 4, column = 3, columnspan = 2)

        self.gamemodebutton = Button(self.topframe, background = "#282828", width = 10,
                             text = "Gamemode", fg = "light gray", command = lambda: self.set_frame(self.gamemode))
        self.gamemodebutton.grid(row = 4, column = 5, columnspan = 2)

        """
        The statistics Frame block
        """
        self.total_currency_label1 = Label(self.stats, text = "Overall currency: ",
                                       fg = "white", bg = "#3c3c3c")
        self.total_currency_label2 = Label(self.stats, text = self.total_currency_int,
                                       fg = "white", bg = "#3c3c3c")
        self.total_currency_label1.grid(row = 1, column = 1, sticky = "w")
        self.total_currency_label2.grid(row = 1, column = 2,  sticky = "e")

        self.building_list_label1 = Label(self.stats, text = "Size of pirate fleet: ",
                                       fg = "white", bg = "#3c3c3c")
        self.building_list_label2 = Label(self.stats, text = len(self.building_list),
                                       fg = "white", bg = "#3c3c3c")
        self.building_list_label1.grid(row = 2, column = 1, sticky = "w")
        self.building_list_label2.grid(row = 2, column = 2, sticky = "e")

        self.building1_label1 = Label(self.stats, text = "Number of Cruisers: ",
                                       fg = "white", bg = "#3c3c3c")
        self.building1_label2 = Label(self.stats, text = len(self.Building1.adoptees),
                                       fg = "white", bg = "#3c3c3c")
        self.building1_label1.grid(row = 3, column = 1, sticky = "w")
        self.building1_label2.grid(row = 3, column = 2, sticky = "e")

        self.building2_label1 = Label(self.stats, text = "Number of Fighter ships: ",
                                       fg = "white", bg = "#3c3c3c")
        self.building2_label2 = Label(self.stats, text = len(self.Building2.adoptees),
                                       fg = "white", bg = "#3c3c3c")
        self.building2_label1.grid(row = 4, column = 1, sticky = "w")
        self.building2_label2.grid(row = 4, column = 2, sticky = "e")

        self.building3_label1 = Label(self.stats, text = "Number of Battleships: ",
                                       fg = "white", bg = "#3c3c3c")
        self.building3_label2 = Label(self.stats, text = len(self.Building3.adoptees),
                                       fg = "white", bg = "#3c3c3c")
        self.building3_label1.grid(row = 5, column = 1, sticky = "w")
        self.building3_label2.grid(row = 5, column = 2, sticky = "e")

        self.building4_label1 = Label(self.stats, text = "Number of Warstations: ",
                                       fg = "white", bg = "#3c3c3c")
        self.building4_label2 = Label(self.stats, text = len(self.Building4.adoptees),
                                       fg = "white", bg = "#3c3c3c")
        self.building4_label1.grid(row = 6, column = 1, sticky = "w")
        self.building4_label2.grid(row = 6, column = 2, sticky = "e")

        self.upgrade_list_label1 = Label(self.stats, text = "Number of upgrades bought: ",
                                       fg = "white", bg = "#3c3c3c")
        self.upgrade_list_label2 = Label(self.stats, text = "0",
                                       fg = "white", bg = "#3c3c3c")
        self.upgrade_list_label1.grid(row = 7, column = 1, sticky = "w")
        self.upgrade_list_label2.grid(row = 7, column = 2,  sticky = "e")

        self.click_strength_label1 = Label(self.stats, text = "Strength of a click: ",
                                       fg = "white", bg = "#3c3c3c")
        self.click_strength_label2 = Label(self.stats, text = str(self.click_strength).split(".")[0],
                                       fg = "white", bg = "#3c3c3c")
        self.click_strength_label1.grid(row = 8, column = 1, sticky = "w")
        self.click_strength_label2.grid(row = 8, column = 2,  sticky = "e")
        
        self.time_label1 = Label(self.stats, text = "Time spent pillaging: ",
                                       fg = "white", bg = "#3c3c3c")
        self.time_label2 = Label(self.stats, text = "0",
                                       fg = "white", bg = "#3c3c3c")
        self.time_label1.grid(row = 9, column = 1, sticky = "w")
        self.time_label2.grid(row = 9, column = 2,  sticky = "e")
        
        self.empty_label1 = Label(self.stats, text = "|  /  /  /  /  /  /  /  /  /  /  /  /  /  /",
                                  fg = "white", bg = "#3c3c3c")
        self.empty_label2 = Label(self.stats, text = "/  /  /  /  /  /  |",
                                  fg = "white", bg = "#3c3c3c")
        
        self.empty_label1.grid(row = 10, column = 1, sticky = "w")
        self.empty_label2.grid(row = 10, column = 2,  sticky = "e")
        #to be added: check if theres an update function to widgets, so that the statistics updating can be done more effectively
        """
        The huge building Frame block
        """
        # to be added: lock all text widgets, so that the player cannot write in them
        #BUILDING 1 BLOCK
        self.building1 = Frame(self.buildings, bg = "#3c3c3c", highlightthickness = 1,
                          highlightbackground = "#000000")
        self.building1.grid(row = 1, column = 1, columnspan = 3, padx = 2, pady = 2,
                       sticky = "nesw")
        self.building1_label = Label(self.building1, text = "Cruiser", font = ("", 12),
                               fg = "#ff0d0d", background = "#3c3c3c")
        self.building1_label.grid(row = 1, rowspan = 3, column = 1)#, padx = 5, pady = 5)
        self.building1_button = Button(self.building1, text = "Build", background = "gray",
                                 command = lambda building = self.Building1,
                                 frame = self.building1: self.create_building(building, frame))
        self.building1_button.grid(row = 1, rowspan = 3, column = 2, padx = 5, pady = 5)
        self.building1_text = Text(self.building1, height = 3, width = 13,
                                  font = ("", 9), fg = "#ff0d0d",
                                  background = "#3c3c3c", borderwidth = 0)
        self.building1_text.grid(row = 1, column = 3, sticky = "e")#, pady = 5, padx = 5, sticky = "e")
        self.building1_text.insert("1.0", "range = 10\nstrength = 1\ncost = 15")
        self.Building1.frame = self.building1
        self.update_building(self.Building1.frame, self.Building1)
        
        #BUILDING 2 BLOCK
        self.building2 = Frame(self.buildings, bg = "#3c3c3c", highlightthickness = 1,
                          highlightbackground = "#000000")
        self.building2.grid(row = 2, column = 1, padx = 2, pady = 2, sticky = "nesw")
        self.building2_label = Label(self.building2, text = "Fighter ship", font = ("", 12),
                               fg = "yellow", background = "#3c3c3c")
        self.building2_label.grid(row = 1, column = 1)#, padx = 5, pady = 5)
        self.building2_button = Button(self.building2, text = "Build", background = "gray",
                                 command = lambda building = self.Building2,
                                 frame = self.building2: self.create_building(building, frame))
        self.building2_button.grid(row = 1, column = 2, padx = 5, pady = 5)
        self.building2_text = Text(self.building2, height = 3, width = 13, font = ("", 9),
                             fg = "yellow", background = "#3c3c3c", borderwidth = 0)
        self.building2_text.grid(row = 1, column = 3)#, pady = 5, padx = 5)
        self.building2_text.insert("1.0", "range = 20\nstrength = 15\ncost = 200")
        self.Building2.frame = self.building2
        self.update_building(self.Building2.frame, self.Building2)
        
        #BUILDING 3 BLOCK
        self.building3 = Frame(self.buildings, bg = "#3c3c3c", highlightthickness = 1,
                          highlightbackground = "#000000")
        self.building3.grid(row = 3, column = 1, padx = 2, pady = 2, sticky = "nesw")
        self.building3_label = Label(self.building3, text = "Battleship", font = ("", 12),
                               fg = "green", background = "#3c3c3c")
        self.building3_label.grid(row = 1, column = 1)#, padx = 5, pady = 5)
        self.building3_button = Button(self.building3, text = "Build", background = "gray",
                                 command = lambda building = self.Building3,
                                 frame = self.building3: self.create_building(building, frame))
        self.building3_button.grid(row = 1, column = 2, padx = 5, pady = 5)
        self.building3_text = Text(self.building3, height = 3, width = 13, font = ("", 9),
                             fg = "green", background = "#3c3c3c", borderwidth = 0)
        self.building3_text.grid(row = 1, column = 3)#, pady = 5, padx = 5)
        self.building3_text.insert("1.0", "range = 25\nstrength = 200\ncost = 3000")
        self.Building3.frame = self.building3
        self.update_building(self.Building3.frame, self.Building3)
        
        #BUILDING 4 BLOCK
        self.building4 = Frame(self.buildings, bg = "#3c3c3c", highlightthickness = 1,
                          highlightbackground = "#000000")
        self.building4.grid(row = 4, column = 1, padx = 2, pady = 2, sticky = "nesw")
        self.building4_label = Label(self.building4, text = "Warstation", font = ("", 12),
                               fg = "dark blue", background = "#3c3c3c")
        self.building4_label.grid(row = 1, column = 1)#, padx = 5, pady = 5)
        self.building4_button = Button(self.building4, text = "Build", background = "gray",
                                 command = lambda building = self.Building4,
                                 frame = self.building4: self.create_building(building, frame))
        self.building4_button.grid(row = 1, column = 2, padx = 5, pady = 5)
        self.building4_text = Text(self.building4, height = 3, width = 13, font = ("", 9),
                             fg = "dark blue", background = "#3c3c3c", borderwidth = 0)
        self.building4_text.grid(row = 1, column = 3)#, pady = 5, padx = 5)
        self.Building4.frame = self.building4
        self.update_building(self.Building4.frame, self.Building4)

        #text disabling block
        self.building1_text.config(state = DISABLED)
        self.building2_text.config(state = DISABLED)
        self.building3_text.config(state = DISABLED)
        self.building4_text.config(state = DISABLED)

        """
        The gamemode frame block
        """
        #gamemode 1 block
        self.gamemode1 = Frame(self.gamemode, bg = "#3c3c3c", highlightthickness = 1,
                          highlightbackground = "#000000")
        self.gamemode1.grid(row = 1, column = 1, columnspan = 3, padx = 2, pady = 2,
                       sticky = "nesw")
        self.gamemode1_label = Label(self.gamemode1, text = "Random", font = ("", 12),
                               fg = "#ff0d0d", background = "#3c3c3c")
        self.gamemode1_label.grid(row = 1, column = 1, padx = 5, pady = 5)
        self.gamemode1_button = Button(self.gamemode1, text = "Change", background = "gray",
                                 command = lambda gamemode = 1: self.gamemode_movement(gamemode))
        self.gamemode1_button.grid(row = 1, column = 2, padx = 5, pady = 5, sticky = "e")
        self.gamemode1_text = Text(self.gamemode1, height = 2, width = 30, font = ("", 9),
                             fg = "#ff0d0d", background = "#3c3c3c", borderwidth = 0)
        self.gamemode1_text.grid(row = 2, column = 1, columnspan = 2, pady = 5, padx = 5, sticky = "w")
        self.gamemode1_text.insert("1.0", "Merchants go in straight lines, \nbut bounce randomly.")

        #gamemode 2 block
        self.gamemode2 = Frame(self.gamemode, bg = "#3c3c3c", highlightthickness = 1,
                          highlightbackground = "#000000")
        self.gamemode2.grid(row = 2, column = 1, columnspan = 3, padx = 2, pady = 2,
                       sticky = "nesw")
        self.gamemode2_label = Label(self.gamemode2, text = "Classic", font = ("", 12),
                               fg = "yellow", background = "#3c3c3c")
        self.gamemode2_label.grid(row = 1, column = 1, padx = 5, pady = 5)
        self.gamemode2_button = Button(self.gamemode2, text = "Change", background = "gray",
                                 command = lambda gamemode = 2: self.gamemode_movement(gamemode))
        self.gamemode2_button.grid(row = 1, column = 2, padx = 5, pady = 5, sticky = "e")
        self.gamemode2_text = Text(self.gamemode2, height = 2, width = 30, font = ("", 9),
                             fg = "yellow", background = "#3c3c3c", borderwidth = 0)
        self.gamemode2_text.grid(row = 2, column = 1, columnspan = 2, pady = 5, padx = 5, sticky = "w")
        self.gamemode2_text.insert("1.0", "Merchants travel diagonally, \nlike the classic screensaver.")
        #gamemode 3 block
        self.gamemode3 = Frame(self.gamemode, bg = "#3c3c3c", highlightthickness = 1,
                          highlightbackground = "#000000")
        self.gamemode3.grid(row = 3, column = 1, columnspan = 3, padx = 2, pady = 2,
                       sticky = "nesw")
        self.gamemode3_label = Label(self.gamemode3, text = "Transgalactic route", font = ("", 12),
                               fg = "green", background = "#3c3c3c")
        self.gamemode3_label.grid(row = 1, column = 1, padx = 5, pady = 5)
        self.gamemode3_button = Button(self.gamemode3, text = "Change", background = "gray",
                                 command = lambda gamemode = 3: self.gamemode_movement(gamemode))
        self.gamemode3_button.grid(row = 1, column = 2, padx = 5, pady = 5, sticky = "e")
        self.gamemode3_text = Text(self.gamemode3, height = 2, width = 30, font = ("", 9),
                             fg = "green", background = "#3c3c3c", borderwidth = 0)
        self.gamemode3_text.grid(row = 2, column = 1, columnspan = 2, pady = 5, padx = 5, sticky = "w")
        self.gamemode3_text.insert("1.0", "Merchants go rougly from top right \ncorner to bottom left.")

        #gamemode 4 block
        self.gamemode4 = Frame(self.gamemode, bg = "#3c3c3c", highlightthickness = 1,
                          highlightbackground = "#000000")
        self.gamemode4.grid(row = 4, column = 1, columnspan = 3, padx = 2, pady = 2,
                       sticky = "nesw")
        self.gamemode4_label = Label(self.gamemode4, text = "Wormhole", font = ("", 12),
                               fg = "dark blue", background = "#3c3c3c")
        self.gamemode4_label.grid(row = 1, column = 1, padx = 5, pady = 5)
        self.gamemode4_button = Button(self.gamemode4, text = "Change", background = "gray",
                                 command = lambda gamemode = 4: self.gamemode_movement(gamemode))
        self.gamemode4_button.grid(row = 1, column = 2, padx = 5, pady = 5, sticky = "e")
        self.gamemode4_text = Text(self.gamemode4, height = 2, width = 30, font = ("", 9),
                             fg = "dark blue", background = "#3c3c3c", borderwidth = 0)
        self.gamemode4_text.grid(row = 2, column = 1, columnspan = 2, pady = 5, padx = 5, sticky = "w")
        self.gamemode4_text.insert("1.0", "Merchants travel from top right \nto the middle in a spiral pattern.")

        #text disabling block
        self.gamemode1_text.config(state = DISABLED)
        self.gamemode2_text.config(state = DISABLED)
        self.gamemode3_text.config(state = DISABLED)
        self.gamemode4_text.config(state = DISABLED)
        """
        The  upgrade frame block
        """
        #to be added: change grids to show whole descriptions (3 / 1 - left / right)
        #upgrade 1 block
        self.upgrade1 = Frame(self.upgrades, bg = "#3c3c3c", highlightthickness = 1,
                              highlightbackground = "#000000")
        self.upgrade1.grid(row = 1, column = 1, columnspan = 3, padx = 2, pady = 2,  sticky = "nesw")
        self.upgrade1_label = Label(self.upgrade1, text = self.Upgrade1.name, font = ("", 12),# to be added: start counting in the name after the first upgrade
                                   fg = "white", background = "#3c3c3c")
        self.upgrade1_label.grid(row = 1, column = 1,padx = 5, pady = 5)
        self.upgrade1_button = Button(self.upgrade1, text = "Upgrade", background = "gray",
                                 command = lambda upgrade = self.Upgrade1: self.buy_upgrade(upgrade))
        self.upgrade1_button.grid(row = 1, column = 2, padx = 5, pady = 5, sticky = "e")
        self.upgrade1_text = Text(self.upgrade1, height = 3, width = 20, font = ("", 9),
                             fg = "white", background = "#3c3c3c", borderwidth = 0)
        self.upgrade1_text.grid(row = 2, column = 1, pady = 5, padx = 5, sticky = "w")
        self.upgrade1_text.insert("1.0", "Strength of your click will be 10% of the sum\n of strength of all pirates.")
        self.upgrade1price = Label(self.upgrade1,
                                   text = "Price: " + self.round_a_number(self.Upgrade1.price),
                                   font = ("", 8), fg = "white",
                                   background = "#3c3c3c")
        self.upgrade1price.grid(row = 2, column = 2)
        self.Upgrade1.frame = self.upgrade1

        #upgrade2 block
        self.upgrade2 = Frame(self.upgrades, bg = "#3c3c3c", highlightthickness = 1,
                              highlightbackground = "#000000")
        self.upgrade2.grid(row = 2, column = 1, columnspan = 3, padx = 2, pady = 2,  sticky = "nesw")
        self.upgrade2_label = Label(self.upgrade2, text = self.Upgrade2.name, font = ("", 12),
                                   fg = "red", background = "#3c3c3c")
        self.upgrade2_label.grid(row = 1, column = 1,padx = 5, pady = 5)
        self.upgrade2_button = Button(self.upgrade2, text = "Upgrade", background = "gray",
                                 command = lambda upgrade = self.Upgrade2: self.buy_upgrade(upgrade))
        self.upgrade2_button.grid(row = 1, column = 2, padx = 5, pady = 5, sticky = "e")
        self.upgrade2_text = Text(self.upgrade2, height = 1, width = 30, font = ("", 9),
                             fg = "red", background = "#3c3c3c", borderwidth = 0)
        self.upgrade2_text.grid(row = 2, column = 1, columnspan = 2, pady = 5, padx = 5, sticky = "w")
        self.upgrade2_text.insert("1.0", "Increase cruiser strength.")
        self.upgrade2price = Label(self.upgrade2,
                                   text = "Price: " + self.round_a_number(self.Upgrade2.price),
                                   font = ("", 8), fg = "red",
                                   background = "#3c3c3c")
        self.upgrade2price.grid(row = 2, column = 2)
        self.Upgrade2.frame = self.upgrade2

        #upgrade3 block
        self.upgrade3 = Frame(self.upgrades, bg = "#3c3c3c", highlightthickness = 1,
                              highlightbackground = "#000000")
        self.upgrade3.grid(row = 3, column = 1, columnspan = 3, padx = 2, pady = 2,  sticky = "nesw")
        self.upgrade3_label = Label(self.upgrade3, text = self.Upgrade3.name, font = ("", 12),
                                   fg = "yellow", background = "#3c3c3c")
        self.upgrade3_label.grid(row = 1, column = 1,padx = 5, pady = 5)
        self.upgrade3_button = Button(self.upgrade3, text = "Upgrade", background = "gray",
                                 command = lambda upgrade = self.Upgrade3: self.buy_upgrade(upgrade))
        self.upgrade3_button.grid(row = 1, column = 2, padx = 5, pady = 5, sticky = "e")
        self.upgrade3_text = Text(self.upgrade3, height = 1, width = 30, font = ("", 9),
                             fg = "yellow", background = "#3c3c3c", borderwidth = 0)
        self.upgrade3_text.grid(row = 2, column = 1, columnspan = 2, pady = 5, padx = 5, sticky = "w")
        self.upgrade3_text.insert("1.0", "Increase fighter ship strength")
        self.upgrade3price = Label(self.upgrade3,
                                   text = "Price: " + self.round_a_number(self.Upgrade3.price),
                                   font = ("", 8), fg = "yellow",
                                   background = "#3c3c3c")
        self.upgrade3price.grid(row = 2, column = 2, sticky = "e")
        self.Upgrade3.frame = self.upgrade3

        #upgrade4 block
        self.upgrade4 = Frame(self.upgrades, bg = "#3c3c3c", highlightthickness = 1,
                              highlightbackground = "#000000")
        self.upgrade4.grid(row = 4, column = 1, columnspan = 3, padx = 2, pady = 2,  sticky = "nesw")
        self.upgrade4_label = Label(self.upgrade4, text = self.Upgrade4.name, font = ("", 12),
                                   fg = "green", background = "#3c3c3c")
        self.upgrade4_label.grid(row = 1, column = 1,padx = 5, pady = 5)
        self.upgrade4_button = Button(self.upgrade4, text = "Upgrade", background = "gray",
                                 command = lambda upgrade = self.Upgrade4: self.buy_upgrade(upgrade))
        self.upgrade4_button.grid(row = 1, column = 2, padx = 5, pady = 5, sticky = "e")
        self.upgrade4_text = Text(self.upgrade4, height = 1, width = 30, font = ("", 9),
                             fg = "green", background = "#3c3c3c", borderwidth = 0)
        self.upgrade4_text.grid(row = 2, column = 1, columnspan = 2, pady = 5, padx = 5, sticky = "w")
        self.upgrade4_text.insert("1.0", "Increase battleship strength.")
        self.upgrade4price = Label(self.upgrade4,
                                   text = "Price: " + self.round_a_number(self.Upgrade4.price),
                                   font = ("", 8), fg = "green",
                                   background = "#3c3c3c")
        self.upgrade4price.grid(row = 2, column = 2)
        self.Upgrade4.frame = self.upgrade4

        #upgrade5 block
        self.upgrade5 = Frame(self.upgrades, bg = "#3c3c3c", highlightthickness = 1,
                              highlightbackground = "#000000")
        self.upgrade5.grid(row = 5, column = 1, columnspan = 3, padx = 2, pady = 2,  sticky = "nesw")
        self.upgrade5label = Label(self.upgrade5, text = self.Upgrade5.name, font = ("", 12),
                                   fg = "dark blue", background = "#3c3c3c")
        self.upgrade5label.grid(row = 1, column = 1,padx = 5, pady = 5)
        self.upgrade5button = Button(self.upgrade5, text = "Upgrade", background = "gray",
                                 command = lambda upgrade = self.Upgrade5: self.buy_upgrade(upgrade))
        self.upgrade5button.grid(row = 1, column = 2, padx = 5, pady = 5, sticky = "e")
        self.upgrade5text = Text(self.upgrade5, height = 1, width = 30, font = ("", 9),
                             fg = "dark blue", background = "#3c3c3c", borderwidth = 0)
        self.upgrade5text.grid(row = 2, column = 1, columnspan = 2, pady = 5, padx = 5, sticky = "w")
        self.upgrade5text.insert("1.0", "Increase warstation strength.")
        self.upgrade5price = Label(self.upgrade5,
                                   text = "Price: " + self.round_a_number(self.Upgrade5.price),
                                   font = ("", 8), fg = "dark blue",
                                   background = "#3c3c3c")
        self.upgrade5price.grid(row = 2, column = 2)
        self.Upgrade5.frame = self.upgrade5

        #upgrade6 block
        self.upgrade6 = Frame(self.upgrades, bg = "#3c3c3c", highlightthickness = 1,
                              highlightbackground = "#000000")
        self.upgrade6.grid(row = 6, column = 1, columnspan = 3, padx = 2, pady = 2,  sticky = "nesw")
        self.upgrade6label = Label(self.upgrade6, text = self.Upgrade6.name, font = ("", 12),
                                   background = "#3c3c3c")
        self.upgrade6label.grid(row = 1, column = 1,padx = 5, pady = 5)
        self.upgrade6button = Button(self.upgrade6, text = "Upgrade", background = "gray",
                                 command = lambda upgrade = self.Upgrade6: self.buy_upgrade(upgrade))
        self.upgrade6button.grid(row = 1, column = 2, padx = 2, pady = 5, sticky = "e")
        self.upgrade6text = Text(self.upgrade6, height = 1, width = 30, font = ("", 9),
                                 background = "#3c3c3c", borderwidth = 0)
        self.upgrade6text.grid(row = 2, column = 1, columnspan = 2, pady = 5, padx = 5, sticky = "w")
        self.upgrade6text.insert("1.0", "Increase range of all pirates.")
        self.upgrade6price = Label(self.upgrade6,
                                   text = "Price: " + self.round_a_number(self.Upgrade6.price),
                                   font = ("", 8), background = "#3c3c3c")
        self.upgrade6price.grid(row = 2, column = 2)
        self.Upgrade6.frame = self.upgrade6
        
        #text disabling block
        self.upgrade1_text.config(state = DISABLED)
        self.upgrade2_text.config(state = DISABLED)
        self.upgrade3_text.config(state = DISABLED)
        self.upgrade4_text.config(state = DISABLED)
        self.upgrade5text.config(state = DISABLED)
        self.upgrade6text.config(state = DISABLED)

        try:
            self.load("piratestash.txt")
        except:
            popup = Toplevel(self.window)
            popup.geometry("500x100")
            popup_text = Text(popup)
            popup_text.insert("1.0", "Captain, we stumbled upon a prosperous trade route!\nLet's start our pirate bussiness here by pillaging the ships \ncoming through here!\nWe could even hire other pirate ships, to do the job for us.")
            popup_text.pack()

        self.window.mainloop()

    def save(self):
        f = open("piratestash.txt", "w")
        f.write(str(int(self.total_currency_int)) + "\n")
        f.write(str(self.gamemode_int) + "\n")
        f.write(str(self.start_time) + "\n")
        interim_string = ""
        for building in self.building_list:
            interim_string += str(building.name) + "," + \
                              str(building.turtle.xcor()) + "," + \
                              str(building.turtle.ycor()) + ";"
        f.write(interim_string + "\n")
        interim_string = ""
        for upgrade in self.upgrade_list:
            interim_string += upgrade.name.replace(upgrade.name.split(" ")[-1], "") + ";"
        f.write(str(interim_string) + "\n")
        f.close()

    def load(self, file: str):
        if file == "":
            path = filedialog.askopenfile(initialdir="/", title="Select file",
                    filetypes=(("txt files", "*.txt"), ("all files", "*.*")))
            file = path.name
        with open(file, "r") as f:
            contents = f.readlines()
            if len(contents) < 5:
                return
            for content in contents:
                content.replace("\n", "")
            self.total_currency_int = int(contents[0])
            self.currency_int += self.total_currency_int
            self.gamemode_int = int(contents[1])
            self.start_time = float(contents[2])
            building_list = contents[3].split(";")[0:-1]
            if len(contents) == 5:
                upgrade_list = contents[4].split(";")[0:-1]
            else:
                upgrade_list = []
            for building in building_list:
                self.a = 1
                building_name = building.split(",")[0]
                if building_name == self.Building1.name:
                    building_name = self.Building1
                elif building_name == self.Building2.name:
                    building_name = self.Building2
                elif building_name == self.Building3.name:
                    building_name = self.Building3
                elif building_name == self.Building4.name:
                    building_name = self.Building4
                self.place_turtle((float(building.split(",")[1]) + int(self.canvas.cget("width")) / 2),
                                  (- float(building.split(",")[2]) + int(self.canvas.cget("height")) / 2),
                                  building_name, building_name.frame)                
            for upgrade in upgrade_list:
                upgrade_name = upgrade.replace(upgrade.split(" ")[-1], "")
                if upgrade_name == self.Upgrade1.name.replace(self.Upgrade1.name.split(" ")[-1], "") or upgrade_name == (self.Upgrade1.name + " "):
                    upgrade_name = self.Upgrade1
                elif upgrade_name == self.Upgrade2.name.replace(self.Upgrade2.name.split(" ")[-1], ""):
                    upgrade_name = self.Upgrade2
                elif upgrade_name == self.Upgrade3.name.replace(self.Upgrade3.name.split(" ")[-1], ""):
                    upgrade_name = self.Upgrade3
                elif upgrade_name == self.Upgrade4.name.replace(self.Upgrade4.name.split(" ")[-1], ""):
                    upgrade_name = self.Upgrade4
                elif upgrade_name == self.Upgrade5.name.replace(self.Upgrade5.name.split(" ")[-1], ""):
                    upgrade_name = self.Upgrade5
                elif upgrade_name == self.Upgrade6.name.replace(self.Upgrade6.name.split(" ")[-1], ""):
                    upgrade_name = self.Upgrade6

                self.buy_upgrade(upgrade_name)

    def check_position(self, xcor1, ycor1, xcor2, ycor2, hitbox) -> bool:
        if (xcor1 <= (xcor2 + hitbox)) and (xcor1 >= (xcor2 - hitbox)):
            if (ycor1 <= (ycor2 + hitbox))  and (ycor1 >= (ycor2 - hitbox)):
                return True

    def canvas_click(self, event: Event):
        if self.b == 1:
            event_xcor = event.x - int(self.canvas.cget("width")) / 2
            event_ycor = -event.y + int(self.canvas.cget("height")) / 2
            if self.check_position(self.merchant.xcor(), self.merchant.ycor(),
                                   event_xcor, event_ycor,
                                   self.click_range) == True:
                self.currency_int += self.click_strength * self.speed
                self.total_currency_int += self.click_strength * self.speed
                self.update_currency()


    def round_a_number(self, number) -> str:
        if number >= 1000000000000:
            otherstr = str(number / 1000000000000)
            string = otherstr.split(".")[0] + "." + \
                          otherstr.split(".")[1][0:2] + "T"
        elif number >= 1000000000:
            otherstr = str(number / 1000000000)
            string = otherstr.split(".")[0] + "." + \
                          otherstr.split(".")[1][0:2] + "G"
        elif number >= 1000000:
            otherstr = str(number / 1000000)
            string = otherstr.split(".")[0] + "." + \
                          otherstr.split(".")[1][0:2] + "M"
        elif number >= 1000:
            otherstr = str(number / 1000)
            string = otherstr.split(".")[0] + "." + \
                          otherstr.split(".")[1][0:2] + "k"
        else:
            otherstr = str(number / 1)
            string = otherstr.split(".")[0] + "." + \
                          otherstr.split(".")[1][0:2]
        if otherstr.split(".")[1][0] == "0":
            otherstr = string.split(".")[0]
            if string[-1] in ["T", "G", "M", "k"]:
                otherstr += string[-1]
            string = otherstr
        return string

    def represent_time(self, time: float) -> str:
        timestr = ""
        for i in range(2):
            timestr = ":" + str(time % 60).split(".")[0] + timestr
            time /= 60
        timestr = ":" + str(time % 24).split(".")[0] + timestr
        if time / 24 < 1:
            timestr = "0" + timestr
        else:
            timestr = str(time / 24).split(".")[0] + timestr
        return timestr

    def update_currency(self):
        currency_str = self.round_a_number(self.currency_int)
        self.currency_label2.configure(text = currency_str)
        total_currency_str = self.round_a_number(self.total_currency_int)
        self.total_currency_label2.configure(text = total_currency_str)


    def update_building(self, frame: Frame, building: Building):
        frame.grid_slaves()[0].config(state = NORMAL)
        frame.grid_slaves()[0].delete("1.0", "end")
        new_hitbox = self.round_a_number(building.hitbox)
        new_power = self.round_a_number(building.power)
        new_price = self.round_a_number(building.price)
        frame.grid_slaves()[0].insert(
            "1.0", "range = " + new_hitbox + "\nstrength = " + \
            new_power + "\ncost = " + new_price)
        frame.grid_slaves()[0].config(state = DISABLED)
        self.building_list_label2.configure(text = len(self.building_list))
        self.building1_label2.configure(text = len(self.Building1.adoptees))
        self.building2_label2.configure(text = len(self.Building2.adoptees))
        self.building3_label2.configure(text = len(self.Building3.adoptees))
        self.building4_label2.configure(text = len(self.Building4.adoptees))
        self.click_strength_label2.configure(text = str(self.click_strength).split(".")[0])


    def play_pause(self, choice: int):
        if choice == 1:
            self.b = 1
            self.play_button.grid_forget()
            self.pause_button.grid(row = 2, column = 3, columnspan = 2)
            self.move_merchant(1)
        if choice == 2:
            self.b = 0
            self.pause_button.grid_forget()
            self.play_button.grid(row = 2, column = 3, columnspan = 2)
        if choice == 3:
            self.speed = self.speed / 2
            if self.speed <= 0.5:
                self.half_speed_button.config(state = DISABLED)
            if self.speed <= 1:
                self.double_speed_button.config(state = NORMAL)
        if choice == 4:
            self.speed = self.speed * 2
            if self.speed >= 2:
                self.double_speed_button.config(state = DISABLED)
            if self.speed >= 1:
                self.half_speed_button.config(state = NORMAL)

    def set_frame(self, frame: str):
        if self.topframe.grid_slaves(row = 5, column = 1) != []:
            self.topframe.grid_slaves(row = 5, column = 1)[0].grid_remove()
        frame.grid(row = 5, column = 1, rowspan = 5, columnspan = 6,
                   sticky = "nesw")


    def place_turtle(self, positionx: float, positiony: float,
                     building: Building, frame: Frame) -> RawTurtle:
        if self.a == 1:
            xcor = positionx - int(self.canvas.cget("width")) / 2
            ycor = -(positiony - int(self.canvas.cget("height")) / 2 )
            new_building = Building(None, None, None, None, None)
            new_building.adopt(building)
            new_building.append_turtle(RawTurtle(self.turtlescreen,
                                                 building.model))
            new_building.turtle.speed(0)
            new_building.turtle.penup()
            new_building.turtle.setpos(xcor, ycor)
            self.building_list.append(new_building)
        self.a += 1
        self.canvas.bind("<Button-1>", lambda event: self.canvas_click(event))
        if self.a >= 2:
            self.currency_int -= building.price
            self.update_currency()
            self.click_strength += building.power * self.click_strength_percent
            building.price *= (1.2 ** len(building.adoptees))
            frame.configure(bg = "#3c3c3c")
            self.update_building(frame, building)  

            for widget in frame.grid_slaves():
                if "button" not in str(widget):
                    widget.configure(bg = "#3c3c3c")

    def create_building(self, building: Building, frame: Frame) -> RawTurtle:
        self.a = 1
        if self.currency_int >= building.price:
            frame.configure(bg = "#1e1e1e")
            for widget in frame.grid_slaves():
                if "button" not in str(widget):
                    widget.configure(bg = "#1e1e1e")
            canvaschoice = 1    
            self.canvas.bind("<Button-1>",
                             lambda event,
                             building = building, frame = frame:
                                 self.place_turtle(event.x, event.y, building, frame))

    def buy_upgrade(self, upgrade: Upgrade):
        if self.currency_int >= upgrade.price:
            self.currency_int -= upgrade.price
            self.update_currency()
            if upgrade.building != None:
                upgrade.building.power *= 2
                self.update_building(upgrade.building.frame, upgrade.building)
                for building in self.building_list:
                    if building.adopted_from == upgrade.building:
                        building.power = upgrade.building.power
            elif self.upgrades.grid_slaves().index(upgrade.frame) == 5:
                if upgrade.counter == 0:
                    self.click_strength_percent = 0.05
                elif upgrade.counter >= 1 and upgrade.counter <= 10:
                    self.click_strength_percent = upgrade.counter * 0.1
                power_sum = 0
                for building in self.building_list:
                    power_sum += building.power
                self.click_strength = power_sum * self.click_strength_percent
                self.upgrade1_text.config(state = NORMAL)
                upgrade.frame.grid_slaves()[1].delete("1.0","end")
                upgrade.frame.grid_slaves()[1].insert("1.0", "Increase the percentage \nyour clicking uses.")
                self.upgrade1_text.config(state = DISABLED)
            elif self.upgrades.grid_slaves().index(upgrade.frame) == 0:
                self.click_range *= 1.5
                self.Building1.hitbox *= 1.5
                self.Building2.hitbox *= 1.5
                self.Building3.hitbox *= 1.5
                self.Building4.hitbox *= 1.5
                self.update_building(self.Building1.frame, self.Building1)
                self.update_building(self.Building2.frame, self.Building2)
                self.update_building(self.Building3.frame, self.Building3)
                self.update_building(self.Building4.frame, self.Building4)
                for building in self.building_list:
                    building.hitbox *= 1.5
            upgrade.update()
            upgrade.frame.grid_slaves()[3].configure(text = upgrade.name)
            new_price = self.round_a_number(upgrade.price)
            upgrade.frame.grid_slaves()[0].configure(text = "Price: " + new_price)
        self.upgrade_list.append(upgrade)
        self.upgrade_list_label2.configure(text = len(self.upgrade_list))
        self.click_strength_label2.configure(text = str(self.click_strength).split(".")[0])
        if "10" in upgrade.name:
            upgrade.frame.grid_slaves()[2].configure(state = DISABLED)

    def orientate_merchant(self, angle: float):
        self.merchant.seth(angle)
        angle = angle % 360
        if angle > 22.5 and angle <= 67.5:
            self.merchant.shape("Images/Merchant_sprite_up_right.gif")
        elif angle > 67.5 and angle <= 112.5:
            self.merchant.shape("Images/Merchant_sprite_up.gif")
        elif angle > 112.5 and angle <= 157.5:
            self.merchant.shape("Images/Merchant_sprite_up_left.gif")
        elif angle > 157.5 and angle <= 202.5:
            self.merchant.shape("Images/Merchant_sprite_left.gif")
        elif angle > 202.5 and angle <= 247.5:
            self.merchant.shape("Images/Merchant_sprite_down_left.gif")
        elif angle > 247.5 and angle <= 292.5:
            self.merchant.shape("Images/Merchant_sprite_down.gif")
        elif angle > 292.5 and angle <= 337.5:
            self.merchant.shape("Images/Merchant_sprite_down_right.gif")
        else:
            self.merchant.shape("Images/Merchant_sprite_right.gif")
            
        
    def gamemode_movement(self, gamemode: int):
        width = int(self.canvas.cget("width"))
        height = int(self.canvas.cget("height"))
        if gamemode != 0:
            if self.merchant != None:
                self.merchant.hideturtle()
                self.merchant = None
            self.gamemode_int = gamemode
        if self.gamemode_int == 0:
            self.gamemode_int = 3
            
        #Turtle creation
        if self.merchant == None:
            self.merchant = RawTurtle(self.turtlescreen)
            self.merchant.penup()
            self.merchant.speed(0)
            if self.gamemode_int == 1:
                self.orientate_merchant(0)
            elif self.gamemode_int == 2:
                self.orientate_merchant(45)
            elif self.gamemode_int == 3:
                fiftyfifty = randint(0, 1)
                if fiftyfifty == 0:
                    self.merchant.goto(width / 2,
                                       randint(height / 4, height / 2))
                elif fiftyfifty == 1:
                    self.merchant.goto(randint(width / 4, width / 2),
                                       height / 2)
                size_ratio = height / width
                self.orientate_merchant(randint(int(225 - (10 * size_ratio)),
                                           int(225 + (10 * (1 / size_ratio)))))
            elif self.gamemode_int == 4:
                self.merchant.goto(width / 2,
                                   height / 2)
                self.orientate_merchant(180)
                self.recursion_counter = 0
                
        #Actual movement
        else:
            
            #Gamemode 1 movement
            if self.gamemode_int == 1:
                if self.merchant.xcor() >= (
                    width / 2 - self.speed):
                    self.orientate_merchant(randint(90, 270))
                elif self.merchant.xcor() <= -(
                       width / 2 + self.speed):
                    self.orientate_merchant(randint(270, 450))
                if self.merchant.ycor() >= (
                    height / 2 - self.speed):
                    self.orientate_merchant(randint(180, 360))
                elif self.merchant.ycor() <= -(
                       height / 2 + self.speed):
                    self.orientate_merchant(randint(0, 180))
                self.merchant.forward(self.speed)
                
            #Gamemode 2 movement
            elif self.gamemode_int == 2:
                if self.merchant.xcor() >= (
                    width / 2 - self.speed) \
                   or self.merchant.xcor() <= -(
                       width / 2 + self.speed):
                    if self.merchant.heading() in (135, 315):
                        self.orientate_merchant(self.merchant.heading() - 90)
                    elif self.merchant.heading() in (45, 225):
                        self.orientate_merchant(self.merchant.heading() + 90)
                if self.merchant.ycor() >= (
                    height / 2 - self.speed) \
                   or self.merchant.ycor() <= -(
                       height / 2 + self.speed):
                    if self.merchant.heading() in (135, 315):
                        self.orientate_merchant(self.merchant.heading() + 90)
                    elif self.merchant.heading() in (45, 225):
                        self.orientate_merchant(self.merchant.heading() - 90)
                self.merchant.forward(self.speed)
                
            #Gamemode 3 movement
            elif self.gamemode_int == 3:
                self.merchant.forward(self.speed)
                if self.merchant.xcor() <= -(
                    width / 2 - self.speed) \
                    or self.merchant.ycor() <= -(
                        height / 2 + self.speed):
                    self.merchant.hideturtle()
                    self.merchant = None
                    self.gamemode_movement(0)
                    
            #Gamemode 4 movement
            elif self.gamemode_int == 4:
                self.merchant.forward(self.speed)
                self.orientate_merchant((self.merchant.heading() + ((self.recursion_counter * self.speed) / width)))
                self.recursion_counter += 1
                if self.recursion_counter / self.speed == 1000:
                    self.merchant.hideturtle()
                    self.merchant = None
                    self.gamemode_movement(0)# to be added: this could probably be way better

     
    def move_merchant(self, choice: int, counter: int = 0):
        if choice == 1:
            while self.b == 1:
                self.gamemode_movement(0)
                merchantx = self.merchant.xcor()
                merchanty = self.merchant.ycor()
                for building in self.building_list:                                #this may need changes
                    if self.check_position(merchantx, merchanty,
                                           building.turtle.xcor(),
                                           building.turtle.ycor(),
                                           building.hitbox) == True:
                            self.currency_int += building.power * self.speed
                            self.total_currency_int += (
                                building.power * self.speed)
                            self.update_currency()
                    """
                    if (merchantx <= (
                        building.turtle.xcor() + building.hitbox)) and \
                        (self.merchant.xcor() >= (
                            building.turtle.xcor() - building.hitbox)):
                        if (merchanty <= (
                            building.turtle.ycor() + building.hitbox)) and \
                            (self.merchant.ycor() >= (
                                building.turtle.ycor() - building.hitbox)):
                    """
                
                self.time_label2.configure(
                    text = self.represent_time(time() - self.start_time))
                if (time() - self.start_time) % 60 <= 1:
                    self.save()

    
clicker_game = ClickerGame()
