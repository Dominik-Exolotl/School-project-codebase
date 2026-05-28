package cz.muni.fi.pb162.zk2;

import java.util.HashSet;
import java.util.Set;

/**
 * A student
 */
public class Student extends AbstractPerson {

    private final StudyProgram studyProgram;
    private final Set<Integer> studiesAt;

    /**
     * Constructor.
     * @param name - student's name
     * @param uco - unique student's UCO
     * @param studyProgram - study program
     */
    public Student(String name, int uco, StudyProgram studyProgram) {
        super(name, uco, 0);
        this.studyProgram = studyProgram;
        this.studiesAt = new HashSet<Integer>();
    }

    public StudyProgram getStudyProgram() {
        return studyProgram;
    }

    public boolean addTeacher(int uco){
        return studiesAt.add(uco);
    }

    public boolean removeTeacher(int uco){
        return studiesAt.remove(uco);
    }
}
