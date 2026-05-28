package cz.muni.fi.pb162.traveling;

import java.util.*;

public class Demo {
    
    private static final Set<Tour> tours = new HashSet<>() {{
        add(new Tour("Ireland", 15000));
        add(new Tour("Scotland", 15000));
        add(new Tour("London", 10000));
        add(new Tour("Ireland", 15000)); // duplicate
        add(new Tour("Ireland", 5000));
    }};
        
    private static final List<Participant> clients = new ArrayList<>() {{
            add(new Participant("Jan Novak", "770605/3344"));
            add(new Participant("Jan Novak", "200605/1234"));
            add(new Participant("Jan Novak", "770605/3344")); // duplicate
            add(new Participant("Jana Novakova", "761201/5555"));
            add(new Participant("Karel Ctvrty", "050505/0505"));
        }};
    
    public static void main(String[] args) throws NoSuchTourException, DuplicateParticipantException {
        TravelAgency agency = new TravelAgency(tours);

        System.out.println("Tours sorted by destination, then by price (cheaper first): " + agency.getSortedTours());

        // correct:
        System.out.println();
        System.out.println("## buyTour - correct cases ...");
        Collection<Participant> failed = agency.buyTour(new Tour("Ireland", 15000), new HashSet<>(clients));
        agency.buyTour(new Tour("London", 10000), new Participant("Karel Ctvrty", "050505/0505"));
        agency.buyTour(new Tour("Ireland", 5000), clients.get(4)); // Karel Ctvrty
        System.out.println("Clients with some tour sorted by name, then ID: ");
        System.out.println(agency.getSortedClients());
        System.out.println("Unsuccessful clients: " + failed);

        System.out.println();
        System.out.println("## buyTour - incorrect cases ...");
        // incorrect individuals:
        try {
            agency.buyTour(null, clients.get(4)); // Karel Ctvrty
            System.out.println("ERROR in calling buyTour with null tour");
        } catch (NoSuchTourException ex) {
        }
        try {
            agency.buyTour(new Tour("Prague", 15000), clients.get(4)); // Karel Ctvrty
            System.out.println("ERROR in calling buyTour with unknown tour");
        } catch (NoSuchTourException ex) {
        }
        try {
            agency.buyTour(new Tour("Ireland", 15000), clients.get(4)); // Karel Ctvrty
            System.out.println("ERROR in calling buyTour - the same tour again");
        } catch (DuplicateParticipantException ex) {
        }

        // incorrect buyTour with a set:
        failed.clear();
        try {
            failed.addAll(agency.buyTour(null, Set.of(clients.get(4))));
            failed.addAll(agency.buyTour(new Tour("Prague", 15000), Set.of(clients.get(4))));
            failed.addAll(agency.buyTour(new Tour("Ireland", 15000), Set.of(clients.get(4))));
        } catch (Exception ex) {
            System.out.println("ERROR - unexpected exception thrown: " + ex.getMessage());
        }
        System.out.println("Clients with some tour sorted by name, then ID: ");
        System.out.println(agency.getSortedClients());
        System.out.println("Unsuccessful clients: " + failed);

        System.out.println();
        System.out.println("Tours to Ireland (the order doesn't matter): " + agency.getTours("Ireland"));
        System.out.println("Has an empty tour: " + agency.hasEmptyTour());
        System.out.println("The average price: " + agency.getAveragePrice());
        System.out.println("The average price when no tours are available: " + (new TravelAgency(Set.of())).getAveragePrice());
        System.out.println("The most expensive tours (the order doesn't matter): " + agency.mostExpensiveTours());
        System.out.println("The most popular tours (the order doesn't matter): " + agency.mostPopularTours());
    }

}
