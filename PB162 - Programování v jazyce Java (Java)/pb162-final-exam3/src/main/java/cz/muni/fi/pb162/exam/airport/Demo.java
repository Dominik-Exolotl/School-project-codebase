package cz.muni.fi.pb162.exam.airport;

import java.io.File;
import java.io.IOException;
import java.util.Set;

/**
 *
 * @author Radek Oslejsek &lt;oslejsek@fi.muni.cz&gt;, Faculty of Informatics MU
 */
public class Demo {
    
    public static void main(String[] args) throws IOException {
        try {
            Gate gate = new Gate(null);
            System.out.println("ERROR: The Gate constructor should fail with exception");
        } catch (RuntimeException ex) {
        } catch (Exception ex) {
            System.out.println("ERROR: Unexpected exception: " + ex);
        }
        try {
            Gate gate = new Gate(Set.of());
            System.out.println("ERROR: The Gate constructor should fail with exception");
        } catch (RuntimeException ex) {
        } catch (Exception ex) {
            System.out.println("ERROR: Unexpected exception: " + ex);
        }
        
        Gate gate = new Gate(Set.of(new EconomyClass(), new BusinessClass()));
        
        gate.goToGate("Karl von Trautenberg", new BusinessClass());
        gate.goToGate("Elon Musk", new BusinessClass());
        gate.goToGate("Pepik Novak", new EconomyClass());
        gate.goToGate("Pavel Student", new EconomyClass());
        gate.goToGate("Jeff Bezos", new BusinessClass());
        
        System.out.println("Waiting people from the ECONOMY class (order DOES matter): ");
        System.out.println(gate.getWaitingPeople(new EconomyClass()));
        System.out.println("Waiting people from the BUSINESS class (order DOES matter): ");
        System.out.println(gate.getWaitingPeople(new BusinessClass()));

        System.out.println();
        System.out.println("Boarding queue (order DOES matter): ");
        System.out.println(gate.getBoardingQueue());
        System.out.println("Order of Karl von Trautenberg: " + gate.getOrderInQueue("Karl von Trautenberg"));
        System.out.println("Order of Pepik Novak: " + gate.getOrderInQueue("Pepik Novak"));
        System.out.println("Order of Unknown Person: " + gate.getOrderInQueue("Unknown Person"));
        
        System.out.println();
        System.out.println("Allowing 4 passengers to board the aircraft...");
        gate.goToAirplane();
        gate.goToAirplane();
        gate.goToAirplane();
        gate.goToAirplane();
        System.out.print("All waiting people: ");
        System.out.println(gate.getBoardingQueue());
        System.out.println("Allowing the last passenger to board the aircraft..");
        gate.goToAirplane();
        System.out.print("All waiting people: ");
        System.out.println(gate.getBoardingQueue());
        
        GateIO gateIO = new GateIO(Set.of(new EconomyClass(), new BusinessClass()));
        System.out.println();
        System.out.println("Re-reading the same passengers from PASSENGERS.txt file...");
        gateIO.readPassengers(new File("PASSENGERS.txt"));
        System.out.println("All waiting people (order DOES matter): ");
        System.out.println(gateIO.getBoardingQueue());

        System.out.println();
        System.out.println("The output of the \"writeQueue\" method: ");
        gateIO.writeQueue(System.out);
    }
}
