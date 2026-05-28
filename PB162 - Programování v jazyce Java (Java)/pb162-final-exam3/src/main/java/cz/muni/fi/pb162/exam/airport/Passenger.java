package cz.muni.fi.pb162.exam.airport;

import java.util.Comparator;

public class Passenger implements Comparable<Passenger>{
    
    private String name;
    private int order;
    private TravelClass tClass;

    public Passenger(String name, int order, TravelClass tClass){
        this.name = name;
        this.order = order;
        this.tClass = tClass;
    }

    public String getName(){
        return name;
    }

    public TravelClass getTravelClass(){
        return tClass;
    }

    public int getOrder(){
        return order;
    }

    public void decOrder(){
        this.order--;
    }

    @Override
    public int compareTo(Passenger o) {
        int tClassComp = o.tClass.getPriority() - tClass.getPriority();
        int orderComp = order - o.order;
        return tClassComp != 0 ? tClassComp : (orderComp != 0 ? orderComp : name.compareTo(o.getName()));
    }

    @Override
    public int hashCode() {
        final int prime = 31;
        int result = 1;
        result = prime * result + ((name == null) ? 0 : name.hashCode());
        return result;
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj)
            return true;
        if (obj == null || getClass() != obj.getClass())
            return false;
        Passenger other = (Passenger) obj;
        return name.equals(other.getName());
    }

    public static class NonPriorityCompare implements Comparator<Passenger>{

        @Override
        public int compare(Passenger o1, Passenger o2) {
            return o1.order - o2.order;
        }
        
    }

}
