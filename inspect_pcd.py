
import sys
import struct

def inspect_pcd(file_path):
    try:
        print(f"Inspecting file: {file_path}")
        
        with open(file_path, 'rb') as f:
            header = []
            fields = []
            type_list = []
            size_list = []
            count_list = []
            data_type = ""
            
            while True:
                line = f.readline().decode('utf-8').strip()
                header.append(line)
                if line.startswith('FIELDS'):
                    fields = line.split()[1:]
                elif line.startswith('TYPE'):
                    type_list = line.split()[1:]
                elif line.startswith('SIZE'):
                    size_list = [int(s) for s in line.split()[1:]]
                elif line.startswith('COUNT'):
                    count_list = [int(c) for c in line.split()[1:]]
                    # Handle implicit count 1 if COUNT line missing (though usually present)
                elif line.startswith('DATA'):
                    data_type = line.split()[1]
                    break
            
            if not count_list:
                count_list = [1] * len(fields)

            print("--- Header Info ---")
            for line in header:
                print(line)
            
            print("\n--- Field Check ---")
            target_fields = ['lidar_x', 'lidar_y', 'lidar_z', 'qx_refl_corrected', 'qy_int_corrected', 'qz_dist_to_lidar', 'qw_incident_angle', 'reflectivity', 'ambient']
            missing = [tf for tf in target_fields if tf not in fields]
            
            if missing:
                print(f"[FAIL] Missing fields: {missing}")
            else:
                print(f"[PASS] All target fields found: {target_fields}")
                
            if data_type == 'ascii':
                line = f.readline().decode('utf-8').strip()
                values = line.split()
                if len(values) == len(fields):
                    print("\n--- First Point Data (ASCII) ---")
                    for field, value in zip(fields, values):
                        if field in target_fields or field in ['x', 'y', 'z', 'time']:
                             print(f"{field}: {value}")
            elif data_type == 'binary':
                # Determine point size
                point_size = 0
                field_offsets = {}
                current_offset = 0
                for i, field in enumerate(fields):
                    field_offsets[field] = current_offset
                    # Use size from header
                    sz = size_list[i]
                    cnt = count_list[i]
                    point_size += sz * cnt
                    current_offset += sz * cnt
                
                print(f"\n--- First Point Data (Binary, size={point_size} bytes) ---")
                data = f.read(point_size)
                # Just print first point again
                if len(data) == point_size:
                    for field in target_fields:
                         if field in field_offsets:
                            offset = field_offsets[field]
                            val = 0
                            if field in ['reflectivity', 'ambient', 'ring']:
                                val = struct.unpack('H', data[offset:offset+2])[0]
                            else:
                                val = struct.unpack('f', data[offset:offset+4])[0]
                            print(f"{field}: {val}")
                
                print("\n--- Scanning for Non-Zero Values (First 10000 points) ---")
                # Reset file pointer to data start? No, we read one point.
                # Actually let's just loop reading points.
                
                non_zero_found = {tf: False for tf in target_fields}
                
                # Check up to 10000 points
                for i in range(10000):
                    data = f.read(point_size)
                    if len(data) != point_size: break
                    
                    for field in target_fields:
                        if non_zero_found[field]: continue
                        
                        if field in field_offsets:
                            offset = field_offsets[field]
                            val = 0
                            if field in ['reflectivity', 'ambient', 'ring']:
                                val = struct.unpack('H', data[offset:offset+2])[0]
                            else:
                                val = struct.unpack('f', data[offset:offset+4])[0]
                            
                            if abs(val) > 1e-6:
                                non_zero_found[field] = True
                                print(f"Found non-zero {field}: {val} at index {i+1}")
                
                print("\n--- Summary ---")
                for field, found in non_zero_found.items():
                    print(f"{field}: {'OK (Non-Zero found)' if found else 'WARNING (All Zero)'}")

    except Exception as e:
        print(f"Error reading file: {e}")

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python3 inspect_pcd.py <path_to_pcd>")
    else:
        inspect_pcd(sys.argv[1])
