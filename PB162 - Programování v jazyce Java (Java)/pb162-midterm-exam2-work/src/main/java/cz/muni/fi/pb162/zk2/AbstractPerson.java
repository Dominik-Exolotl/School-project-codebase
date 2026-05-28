package cz.muni.fi.pb162.zk2;

import java.util.Objects;

/**
 * A person with a name and a unique university ID (UCO)
 */
public abstract class AbstractPerson {

    private final String name;
    private final int uco;
    private final int role; // no time to make an enum

    /**
     * Constructor.
     * @param name - person's name, must not be {@code null}
     * @param uco - unique person's uco
     */
    public AbstractPerson(String name, int uco, int role) {
        this.name = Objects.requireNonNull(name);
        this.uco = uco;
        this.role = role;
    }

    public String getName() {
        return name;
    }

    public int getUco() {
        return uco;
    }

    public int getRole(){
        return role;
    }

    @Override
    public String toString() {
        return name + " (" + uco + ")";
    }

}
