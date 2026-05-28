package cz.muni.fi.pb162.zk2;

import java.util.Collection;
import java.util.Comparator;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import java.util.Set;
import java.util.stream.Stream;

public class University {
    
    private final Map<AbstractPerson, Collection<AbstractPerson>> academicMap;

    public University(){
        academicMap = new HashMap<AbstractPerson, Collection<AbstractPerson>>();
    }

    private Stream<Integer> ucoStream(){
        return academicMap
                        .keySet()
                        .stream()
                        .map((AbstractPerson person) -> person.getUco());
    }

    public boolean addTeacher(Teacher teacher){
        if (teacher == null || ucoStream().filter((Integer uco) -> uco == teacher.getUco()).count() >= 1){
            return false;
        }
        academicMap.put(teacher, new HashSet<AbstractPerson>());
        return true;
    }

    public boolean addStudent(Teacher teacher, Student student){
        if (student == null || academicMap.get(teacher) == null || academicMap.get(teacher).contains(student)){
            return false;
        }
        if (academicMap.containsKey(student)){
            academicMap.get(student).add(teacher);
        } else{
            academicMap.put(student, new HashSet<AbstractPerson>(Set.of(teacher)));
        }
        academicMap.get(teacher).add(student);
        return true;
    }

    public Collection<Teacher> getTeachers(){
        return academicMap
                    .keySet()
                    .stream()
                    .filter((Object person) -> person instanceof Teacher)
                    .map((AbstractPerson teacher) -> (Teacher) teacher)
                    .toList();
    }

    public Collection<Student> getStudents(){
        return academicMap
                    .keySet()
                    .stream()
                    .filter((Object person) -> person instanceof Student)
                    .map((AbstractPerson student) -> (Student) student)
                    .toList();
    }

    public long removeStudent(Student student){
        if (!academicMap.containsKey(student)){
            return 0;
        }
        Collection<Collection<AbstractPerson>> assigneesWithStudent = academicMap
                                                                            .values()
                                                                            .stream()
                                                                            .filter((Collection<AbstractPerson> assignees) -> assignees.contains(student))
                                                                            .toList();
        assigneesWithStudent.stream().forEach((Collection<AbstractPerson> assignees) -> assignees.remove(student));
        academicMap.remove(student);
        return assigneesWithStudent.stream().count();
    }

    public Collection<Student> getStudents(Teacher teacher){
        return academicMap
                        .get(teacher)
                        .stream()
                        .map((AbstractPerson student) -> (Student) student)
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
        return academicMap
                    .keySet()
                    .stream()
                    .sorted()
                    .toList();
    }


    public Collection<AbstractPerson> getPeopleSortedByName(){
        return academicMap
                    .keySet()
                    .stream()
                    .sorted(new Comparator<AbstractPerson>() {
                            public int compare(AbstractPerson first, AbstractPerson second){
                                int nameComp = first.getName().compareTo(second.getName());
                                return nameComp == 0 ? first.getUco() - second.getUco() : nameComp;
                            }
                        })
                    .toList();
    }

    public double getAverageNumOfStudents(){
        Collection<Integer> auxStream = getTeachers()
                                                .stream()
                                                .map((Teacher teacher) -> academicMap.get(teacher).size())
                                                .toList();
        long size = auxStream.stream().count();
        if (size == 0){
            return -1;
        }
        System.out.println(auxStream.stream().mapToInt(Integer::intValue).sum());
        return auxStream.stream().mapToInt(Integer::intValue).sum() / (float) size;
    }

}
