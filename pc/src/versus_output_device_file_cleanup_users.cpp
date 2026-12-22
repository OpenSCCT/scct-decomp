// versus_output_device_file_cleanup_users.cpp -- marks the end of the exit cleanup in the link
//
// Scaffolding for the link, not part of any unit. The compiler puts functions that run at exit into
// the last code group of the image, .text$yd. The matching tool measures a function up to the next
// one, so this file places an empty function behind that group. It does not affect the cleanup.

#pragma code_seg(".text$z")
void AfterExitCleanups()
{
}
