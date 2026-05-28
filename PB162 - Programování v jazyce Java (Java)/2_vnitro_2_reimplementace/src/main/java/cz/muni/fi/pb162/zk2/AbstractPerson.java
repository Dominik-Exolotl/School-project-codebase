package cz.muni.fi.pb162.zk2;

import java.util.Objects;

/**
 * A person with a name and a unique university ID (UCO)
 */
public abstract class AbstractPerson implements Comparable<AbstractPerson>{

    private final String name;
    private final int uco;

    /**
     * Constructor.
     * @param name - person's name, must not be {@code null}
     * @param uco - unique person's uco
     */
    public AbstractPerson(String name, int uco) {
        this.name = Objects.requireNonNull(name);
        this.uco = uco;
    }

    public String getName() {
        return name;
    }

    public int getUco() {
        return uco;
    }

    @Override
    public String toString() {
        return name + " (" + uco + ")";
    }

    @Override
    public int hashCode() {
        final int prime = 31;
        int result = 1;
        result = prime * result + uco;
        return result;
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj)
            return true;
        if (obj == null || getClass() != obj.getClass())
            return false;
        AbstractPerson other = (AbstractPerson) obj;
        if (uco != other.uco)
            return false;
        return true;
    }

    @Override
    public int compareTo(AbstractPerson other) {
        return Integer.compare(this.uco, other.uco);
    }


}
