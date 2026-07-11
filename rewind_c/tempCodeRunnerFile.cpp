void add_student_after_roll() {
    int roll_no;
    printf("Enter roll number after which to insert: ");
    scanf("%d", &roll_no);
    while (getchar() != '\n');

    Student* target = find_student(1, &roll_no);
    if (target == NULL) {
        printf("Student with roll number %d not found.\n", roll_no);
        return;
    }

    Student* new_student = create_student();
    if (new_student == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    input_student_data(new_student);
    new_student->next = target->next;
    target->next = new_student;
    printf("Student inserted successfully!\n");
}