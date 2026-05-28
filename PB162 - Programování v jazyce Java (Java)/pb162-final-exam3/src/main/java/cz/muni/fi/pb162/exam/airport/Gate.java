package cz.muni.fi.pb162.exam.airport;

import java.util.Collection;
import java.util.List;
import java.util.Set;

public class Gate {
    
    protected PassengerQueue passengers;

    public Gate(Set<TravelClass> classes) throws NullPointerException, InvalidTravelClassException{
        if (classes == null){
            throw new NullPointerException();
        } else if (classes.isEmpty()){
            throw new InvalidTravelClassException();
        }
        passengers = new PassengerQueue(classes);
    }

    public void goToGate(String person, TravelClass tClass) throws NullPointerException, InvalidTravelClassException{
        if (person == null || tClass == null){
            throw new NullPointerException();
        }
        try {
            passengers.add(person, tClass);
        } catch (InvalidTravelClassException e) {
            throw e;
        }
    }

    public Collection<String> getWaitingPeople(TravelClass tClass){
        return passengers
                        .getPassengers()
                        .stream()
                        .filter((Passenger passenger) -> passenger.getTravelClass().equals(tClass))
                        // doesn't need to check non-null or non-existing -> will return empty
                        .sorted(new Passenger.NonPriorityCompare())
                        .map((Passenger passenger) -> passenger.getName())
                        .toList();
    }

    public List<String> getBoardingQueue(){
        return passengers
                    .getPassengers()
                    .stream()
                    .sorted()
                    .map((Passenger passenger) -> passenger.getName())
                    .toList();
    }

    public int getOrderInQueue(String person){
        return getBoardingQueue().indexOf(person);
    }

    public String goToAirplane(){
        return passengers.removePerson(getBoardingQueue().get(0));
    }


}
