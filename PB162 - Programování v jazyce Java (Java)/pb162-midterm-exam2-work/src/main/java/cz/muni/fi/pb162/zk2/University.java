package cz.muni.fi.pb162.zk2;

import java.util.Collection;
import java.util.Comparator;
import java.util.HashMap;
import java.util.Map;
import java.util.stream.Stream;

public class University {
    
    private final Map<Integer, AbstractPerson> ucoMap;

    public University(){
        ucoMap = new HashMap<Integer, AbstractPerson>();
    }

    public boolean addTeacher(Teacher teacher){
        if (teacher == null){
            return false;  // could switch to require nonnull
        }
        return (ucoMap.putIfAbsent(teacher.getUco(), teacher)) == null;
    }

    public boolean addStudent(Teacher teacher, Student student){
        if (student == null || ucoMap.get(teacher.getUco()) == null || teacher.getStudents().contains(student.getUco())){
            return false;
        }
        student.addTeacher(teacher.getUco());
        return teacher.addStudent(student.getUco());
    }

    public Collection<Teacher> getTeachers(){
        return ucoMap
                    .values()
                    .stream()
                    .filter((AbstractPerson person) -> person.getRole() == 1)
                    .map((AbstractPerson person) -> (Teacher) person)
                    .toList();
    }

    public Collection<Student> getStudents(){
        return ucoMap
                    .values()
                    .stream()
                    .filter((AbstractPerson person) -> person.getRole() == 0)
                    .map((AbstractPerson person) -> (Student) person)
                    .toList();
    }

    public int removeStudent(Student student){
        int curAmount = ucoMap.keySet().size();
        return curAmount - (int) getTeachers()
                        .stream()
                        .filter((Teacher teacher) -> teacher.getStudents().contains(student.getUco()))
                        .map((Teacher teacher) -> teacher.removeStudent(student.getUco()))
                        .count();
    }

    public Collection<Student> getStudents(Teacher teacher){
        return teacher
                    .getStudents()
                    .stream()
                    .map((Integer uco) -> (Student) ucoMap.get(uco))
                    .toList();
    }

    public Collection<Student> getStudentsOfStudyProgram(StudyProgram studyProgram){
        return getStudents()
                        .stream()
                        .filter((Student student) -> student
                                                            .getStudyProgram()
                                                            .equals(studyProgram))
                        .toList();
    }

    public Collection<AbstractPerson> getPeopleSortedByUCO(){
        return ucoMap
                    .values()
                    .stream()
                    .sorted(new Comparator<AbstractPerson>() {
            public int compare(AbstractPerson first, AbstractPerson second){
                return first.getUco() - second.getUco();
            }
        }).toList();
    }


    public Collection<AbstractPerson> getPeopleSortedByName(){
        return ucoMap
                    .values()
                    .stream()
                    .sorted(new Comparator<AbstractPerson>() {
                            public int compare(AbstractPerson first, AbstractPerson second){
                                int nameComp = first.getName().compareTo(second.getName());
                                return nameComp == 0 ? 0 : first.getUco() - second.getUco();
                            }
                        })
                    .toList();
    }

    public double getAverageNumOfStudents(){
        Stream<Integer> auxStream = getTeachers()
                                                .stream()
                                                .map((Teacher teacher) -> teacher.getStudents().size());
        return auxStream.reduce(0, Integer::sum) / auxStream.count();
    }

}
