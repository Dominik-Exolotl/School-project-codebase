from typing import List
from turtle import RawTurtle, addshape

Building1model = "Images/Cruiser_sprite.gif"
Building2model = "Images/Fighter_ship_sprite.gif"
Building3model = "Images/Battleship_sprite.gif"
Building4model = "Images/Warstation_sprite.gif"

class Building:
    def __init__(self, name: str, model, hitbox: int, power: int, price: int):
        self.name = name
        self.model = model
        self.hitbox = hitbox
        self.power = power
        self.price = price
        self.adoptees: List = []
        self.frame = None

    def adopt(self, other: 'Building'):
        self.name = other.name
        self.model = other.model
        self.hitbox = other.hitbox
        self.power = other.power
        self.price = other.price
        self.adopted_from = other
        other.adoptees.append(self)
        
    def append_turtle(self, turtle: RawTurtle):
        self.turtle = turtle



class Upgrade:
    def __init__(self, name: str, price: int, building: Building = None):
        self.name = name
        self.price = price
        self.building = building
        self.counter = 0
        self.frame = None
        
    def update(self):
        self.counter += 1
        self.price *= 2
        try:
            self.name = self.name.replace(self.name.split(" ")[-1],
                                          str(int(self.name.split(" ")[-1])+ 1))
        except:
            self.name += " 1"



