package cz.muni.fi.pb162.exam.airport;

public abstract class TravelClass {

    private final String title;
    private final int priority;

    /**
     * Constructor.
     * @param title Short description of the travel class
     * @param priority A unique priority number bigger than zero. The higher number, the more "luxury" class
     */
    public TravelClass(String title, int priority) { 
        if (title == null || title.isBlank()) {
            throw new IllegalArgumentException("type");
        }
        if (priority <= 0) {
            throw new IllegalArgumentException("priority");
        }
        this.title = title;
        this.priority = priority;
    }
    
    @Override
    public String toString() {
        return title + ": " + priority;
    }

    public String getTitle() {
        return title;
    }

    public int getPriority() {
        return priority;
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) {
            return true;
        }
        if (o == null || getClass() != o.getClass()) {
            return false;
        }
        return ((TravelClass) o).priority == this.priority;
    }

    @Override
    public int hashCode() {
        return priority;
    }

}
