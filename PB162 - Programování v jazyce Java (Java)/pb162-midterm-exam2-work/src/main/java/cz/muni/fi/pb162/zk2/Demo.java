package cz.muni.fi.pb162.zk2;

import java.util.List;

public class Demo {

    private static final List<Teacher> TEACHERS = List.of(
            new Teacher("Novak Karel", 4),
            new Teacher("Novak Petr", 2),
            new Teacher("Novakova Jana", 6),
            new Teacher("Novakova Jana", 1),
            new Teacher("Novakova Jana", 1),
            new Teacher("ERROR", 1)
    );

    private static final List<Student> STUDENTS = List.of(
            new Student("Student Pepa", 101, StudyProgram.PVA),
            new Student("Student Pepa", 106, StudyProgram.KYBER),
            new Student("Student Albert", 102, StudyProgram.PVA)
    );

    public static void main(String[] args) {
        University university = new University();

        TEACHERS.forEach(university::addTeacher);
        university.addTeacher(null);
        System.out.println("Teachers (the order doesn't matter): " + university.getTeachers());
        System.out.print("Adding students:");
        System.out.print(" " + university.addStudent(TEACHERS.get(4), STUDENTS.get(0))); // Novakova Jana 8 -> Student Pepa 101
        System.out.print(" " + university.addStudent(TEACHERS.get(0), STUDENTS.get(0))); // Novak Karel 2 -> Student Pepa 101
        System.out.print(" " + university.addStudent(TEACHERS.get(4), STUDENTS.get(1))); // Novakova Jana 8 -> Student Pepa 106
        System.out.print(" " + university.addStudent(TEACHERS.get(4), STUDENTS.get(1))); // Novakova Jana 8 -> Student Pepa 106 (again)
        System.out.print(" " + university.addStudent(TEACHERS.get(4), STUDENTS.get(2))); // Novakova Jana 8 -> Student Albert 102
        System.out.print(" " + university.addStudent(TEACHERS.get(0), STUDENTS.get(2))); // Novak Karel 2 -> Student Albert 102
        System.out.print(" " + university.addStudent(null, STUDENTS.get(2))); // null teacher
        System.out.print(" " + university.addStudent(TEACHERS.get(0), null)); // null student
        System.out.print(" " + university.addStudent(new Teacher("unknown", 10), STUDENTS.get(1))); // non-existing teacher
        System.out.println();

        System.out.println();
        System.out.println("Students of each teacher (the order of students doesn't matter): ");
        System.out.println(TEACHERS.get(0) + ":\t" + university.getStudents(TEACHERS.get(0)));
        System.out.println(TEACHERS.get(1) + ":\t\t" + university.getStudents(TEACHERS.get(1)));
        System.out.println(TEACHERS.get(2) + ":\t" + university.getStudents(TEACHERS.get(2)));
        System.out.println(TEACHERS.get(3) + ":\t" + university.getStudents(TEACHERS.get(3)));

        System.out.println();
        System.out.print("Removing students Student Albert, Unknown Student, and null: ");
        System.out.print(university.removeStudent(STUDENTS.get(2)) + " ");
        System.out.print(university.removeStudent(new Student("Unknown Student", 200, StudyProgram.PVA)) + " ");
        System.out.println(university.removeStudent(null));

        System.out.println();
        System.out.println("Students of each teacher (the order of students doesn't matter): ");
        System.out.println(TEACHERS.get(0) + ":\t" + university.getStudents(TEACHERS.get(0)));
        System.out.println(TEACHERS.get(1) + ":\t\t" + university.getStudents(TEACHERS.get(1)));
        System.out.println(TEACHERS.get(2) + ":\t" + university.getStudents(TEACHERS.get(2)));
        System.out.println(TEACHERS.get(3) + ":\t" + university.getStudents(TEACHERS.get(3)));

        System.out.println();
        System.out.println("All students (the order doesn't matter): ");
        System.out.println(university.getStudents());

        System.out.println();
        System.out.println("Students of the PVA study program:\t" + university.getStudentsOfStudyProgram(StudyProgram.PVA));
        System.out.println("Students of the INF study program:\t" + university.getStudentsOfStudyProgram(StudyProgram.INF));
        System.out.println("Students of the null study program:\t" + university.getStudentsOfStudyProgram(null));

        System.out.println();
        System.out.println("People sorted by UCO: \t " + university.getPeopleSortedByUCO());
        System.out.println("People sorted by name: \t " + university.getPeopleSortedByName());
        System.out.println("Avg number of students: " + university.getAverageNumOfStudents());
        System.out.println("Avg number of students for empty university: " + (new University()).getAverageNumOfStudents());

    }
}
