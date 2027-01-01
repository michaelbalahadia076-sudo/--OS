import pip
pip.main(['install', 'zipfile'])
import zipfile
import os
import sys

def extract_zip(zip_path, extract_to):
    """
    Extracts a ZIP file to the specified directory.
    Handles errors and validates inputs.
    """
    try:
        # Validate file existence
        if not os.path.isfile(zip_path):
            print(f"Error: ZIP file '{zip_path}' not found.")
            return False

        # Ensure output directory exists
        os.makedirs(extract_to, exist_ok=True)

        # Open and extract ZIP
        with zipfile.ZipFile(zip_path, 'r') as zip_ref:
            # Check for corrupt ZIP
            bad_file = zip_ref.testzip()
            if bad_file:
                print(f"Error: ZIP file is corrupted. Problem with '{bad_file}'.")
                return False

            # Extract all files
            zip_ref.extractall(extract_to)
            print(f"Extraction complete. Files saved to '{extract_to}'.")
            return True

    except zipfile.BadZipFile:
        print("Error: The file is not a valid ZIP archive.")
        return False
    except PermissionError:
        print("Error: Permission denied while writing files.")
        return False
    except Exception as e:
        print(f"Unexpected error: {e}")
        return False


if __name__ == "__main__":
    # Default paths
    zip_file = "Nanycon-main.zip"
    output_dir = "Nanycon_extracted"

    # Allow optional arguments
    if len(sys.argv) >= 2:
        zip_file = sys.argv[1]
    if len(sys.argv) >= 3:
        output_dir = sys.argv[2]

    # Run extraction
    success = extract_zip(zip_file, output_dir)
    sys.exit(0 if success else 1)
