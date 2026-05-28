package cz.muni.fi.pb162.traveling;

/**
 * A tour.
 */
public class Tour implements Comparable<Tour> {
    
    private final String destination;
    private final int price;

    /**
     * Constructor.
     * @param destination Destination, must not be {@code null}
     * @param price Price, must be at least zero.
     */
    public Tour(String destination, int price) {
        if (destination == null || destination.isBlank()) { // za isEmpty tretne
            throw new IllegalArgumentException("destination");
        }
            
        if (price < 0) {
            throw new IllegalArgumentException("price");
        }
        
        this.destination = destination;
        this.price = price;
    }
    
    public int getPrice() {
        return price;
    }
    
    public String getDestination() {
        return destination;
    }
    
    @Override
    public String toString() {
        return destination + " (" + price + " Kc)";
    }

    @Override
    public int hashCode() {
        final int prime = 31;
        int result = 1;
        result = prime * result + ((destination == null) ? 0 : destination.hashCode());
        result = prime * result + price;
        return result;
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj)
            return true;
        if (obj == null || obj.getClass() != this.getClass())
            return false;
        Tour other = (Tour) obj;
        return this.destination == other.getDestination() && this.price == other.getPrice();
    }

    @Override
    public int compareTo(Tour o) {
        int nameComp = this.getDestination().compareTo(o.getDestination());
        return nameComp != 0 ? nameComp : Integer.compare(this.price, o.getPrice());
    }

    

}
