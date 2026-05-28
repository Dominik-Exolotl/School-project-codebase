package cz.muni.fi.pb162.zk2;

import java.util.HashSet;
import java.util.Set;

/**
 * A teacher.
 */
public class Teacher extends AbstractPerson {

    private Set<Integer> teaches;

    /**
     * Constructor.
     * @param name - teacher's name
     * @param uco - unique teacher's ID
     */
    public Teacher(String name, int uco) {
        super(name, uco, 1);
        teaches = new HashSet<Integer>();
    }

    public Set<Integer> getStudents(){
        return teaches;
    }

    public boolean addStudent(int uco){
        return teaches.add(uco);
    }
    
    public boolean removeStudent(int uco){
        return teaches.remove(uco);
    }
}
