package cz.muni.fi.pb162.traveling;

/**
 * A participant of a tour.
 */
public class Participant implements Comparable<Participant>{
    
    private final String name;
    private final String id;

    /**
     * Constructor.
     * @param name Participant's name
     * @param id Participant's unique ID
     */
    public Participant(String name, String id) {
        if (name == null || name.isBlank()) {
            throw new IllegalArgumentException("name");
        }
        if (id == null || id.isBlank()) {
            throw new IllegalArgumentException("id");
        }
        this.name = name;
        this.id = id;
    }
    
    @Override
    public String toString() {
        return name + " (id " + id + ")";
    }

    public String getName() {
        return name;
    }

    public String getId() {
        return id;
    }


    @Override
    public int hashCode() {
        final int prime = 31;
        int result = 1;
        result = prime * result + ((id == null) ? 0 : id.hashCode());
        return result;
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj)
            return true;
        if (obj == null || obj.getClass() != this.getClass())
            return false;
        Participant other = (Participant) obj;
        return this.id == other.getId();
    }

    @Override
    public int compareTo(Participant o) {
        int nameComp = this.getName().compareTo(o.getName());
        return nameComp != 0 ? nameComp : this.id.compareTo(o.getId());
    }
}
