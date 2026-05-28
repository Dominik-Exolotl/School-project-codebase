package cz.muni.fi.pb162.zk2;

/**
 * A student
 */
public class Student extends AbstractPerson {

    private final StudyProgram studyProgram;

    /**
     * Constructor.
     * @param name - student's name
     * @param uco - unique student's UCO
     * @param studyProgram - study program
     */
    public Student(String name, int uco, StudyProgram studyProgram) {
        super(name, uco);
        this.studyProgram = studyProgram;
    }

    public StudyProgram getStudyProgram() {
        return studyProgram;
    }
}
