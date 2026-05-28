package cz.muni.fi.pb162.exam.airport;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Optional;
import java.util.Set;

public class PassengerQueue {
    
    private Set<TravelClass> classes;
    private List<Passenger> passengers;

    public PassengerQueue(Set<TravelClass> classes) {
        this.classes = classes;
        this.passengers = new ArrayList<Passenger>();
    }

    public void add(String person, TravelClass tClass) throws InvalidTravelClassException{
        if (!classes.contains(tClass)){
            throw new InvalidTravelClassException();
        }
        passengers.add(new Passenger(person, passengers.size(), tClass));
    }

    public List<Passenger> getPassengers(){
        return Collections.unmodifiableList(passengers);
    }
    
    public String removePerson(String name){
        Optional<Passenger> isRemovable = passengers.stream().filter((Passenger passenger) -> passenger.getName() == name).findFirst();
        if (!isRemovable.isPresent()){ // signifies empty passengers list
            return null;
        }
        Passenger toRemove = isRemovable.get();
        passengers.remove(toRemove);
        passengers
                .stream()
                .filter((Passenger passenger) -> passenger.getOrder() > toRemove.getOrder())
                .forEach((Passenger passenger) -> passenger.decOrder());
        return toRemove.getName();
    }

    public TravelClass getTravelClass(String title){
        Optional<TravelClass> retVal = classes
                                            .stream()
                                            .filter((TravelClass tClass) -> tClass.getTitle() == title)
                                            .findFirst();
        return retVal.isPresent() ? retVal.get() : null;
    }

}
