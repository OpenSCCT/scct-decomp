// versus_uniaudio_error_users.cpp -- a caller compiled without /GL, linked in as context
//
// Never a unit of its own. It keeps the ordinary calling convention of ReportSoundError.
typedef long HRESULT;

void ReportSoundError(HRESULT Result);

void Driver_ErrorUsers(HRESULT Result)
{
    ReportSoundError(Result);
}
