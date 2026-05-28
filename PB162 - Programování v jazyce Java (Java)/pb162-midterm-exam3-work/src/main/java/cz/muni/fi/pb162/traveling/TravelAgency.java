package cz.muni.fi.pb162.traveling;

import java.util.Set;
import java.util.stream.Stream;
import java.util.Map;
import java.util.Collection;
import java.util.Collections;
import java.util.HashMap;
import java.util.HashSet;

public class TravelAgency {
    
    private final Map<Tour, Collection<Participant>> tourMap;

    public TravelAgency(Set<Tour> initialSet){
        if (initialSet == null){
            throw new RuntimeException("Initial set cannot be null");
        }
        tourMap = new HashMap<>();
        initialSet.stream().forEach((Tour tour) -> tourMap.put(tour, null));
    }

    public Collection<Tour> getSortedTours(){
        return tourMap
                    .keySet()
                    .stream()
                    .sorted()
                    .toList();
    }

    private Stream<Tour> unEmptyTours(){
        return getSortedTours()
                            .stream()
                            .filter((Tour tour) -> tourMap.get(tour) != null);
    }

    public Collection<Participant> getSortedClients(){
        return unEmptyTours()
                    .flatMap((Tour tour) -> tourMap.get(tour).stream())
                    .distinct()
                    .sorted()
                    .toList();
    }

    public void buyTour(Tour tour, Participant client) throws DuplicateParticipantException, NoSuchTourException {
        if (tour == null || !tourMap.containsKey(tour)){
            throw new NoSuchTourException();
        }
        if (tourMap.get(tour) != null && tourMap.get(tour).contains(client)){
            throw new DuplicateParticipantException();
        }
        if (tourMap.get(tour) == null){
            tourMap.put(tour, new HashSet<Participant>());
        }
        tourMap.get(tour).add(client);
    }

    public Set<Participant> buyTour(Tour tour, Set<Participant> clients) {
        Set<Participant> faulty = new HashSet<Participant>();
        for (Participant client : clients){
            try {
                buyTour(tour, client);
            } catch (DuplicateParticipantException e) {
                faulty.add(client);
            } catch (NoSuchTourException e){
                faulty.add(client);
            }
        }
        return faulty; 
    }

    public Collection<Tour> getTours(String destination){
        return tourMap
                    .keySet()
                    .stream()
                    .filter((Tour tour) -> tour.getDestination() == destination)
                    .toList();
    }

    public boolean hasEmptyTour(){
        return tourMap
                    .values()
                    .stream()
                    .anyMatch((Collection<Participant> clients) -> clients == null);
    }

    public double getAveragePrice(){
        Collection<Integer> auxStream = tourMap
                                            .keySet()
                                            .stream()
                                            .map((Tour tour) -> tour.getPrice())
                                            .toList();
        long size = auxStream.stream().count();
        if (size == 0){
            return -1;
        }
        return auxStream.stream().mapToInt(Integer::intValue).sum() / (float) size;
    }

    /**
     * dont know if we want an unmodifiable or modifiable set, went with the safer option
     * 
     * @return set of most expensive tours
     */
    public Set<Tour> mostExpensiveTours(){
        int maxPrice = tourMap
                            .keySet()
                            .stream()
                            .mapToInt((Tour tour) -> tour.getPrice())
                            .max()
                            .getAsInt();
        return Collections 
                        .unmodifiableSet(new HashSet<Tour>(tourMap
                                                                .keySet()
                                                                .stream()
                                                                .filter((Tour tour) -> tour.getPrice() == maxPrice)
                                                                .toList()));
    }
    
    /**
     * Doesn't use unEmpty, because empty tours may still be the most popular
     * 
     * @return set of most popular tours
     */
    public Set<Tour> mostPopularTours(){
        int maxClients = tourMap
                            .keySet()
                            .stream()
                            .mapToInt((Tour tour) -> tourMap.get(tour) != null ? tourMap.get(tour).size() : 0)
                            .max()
                            .getAsInt();
        return Collections
                        .unmodifiableSet(new HashSet<Tour>(tourMap
                                                                .keySet()
                                                                .stream()
                                                                .filter((Tour tour) -> tourMap.get(tour) != null && tourMap.get(tour).size() == maxClients)
                                                                .toList()));
    }

}
