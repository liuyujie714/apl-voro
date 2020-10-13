#include "leafletdetector.hpp"


//LeafletDetector::LeafletDetector(){}

//QHash<QString, vector<int>> LeafletDetector::lipid_orientation(SimulationFrame frame, vector<AtomMeta> atom_meta, setup_parameters setup_params)
//{
//    QHash<QString, vector<int>> leaflets;
//    vector<QVector3D> lipid;
//    int molecule_id = atom_meta[0].molecule_number;
//    int key_atom_id;
//    lipid.push_back(frame.atom_coordinates[0]);
//    QList<int> protein_indices;
//    index_parser::index_list(setup_params.index, setup_params.protein_names, &protein_indices);
//    for (unsigned int i = 1; i < atom_meta.size(); i++)
//    {
//        if (!protein_indices.contains(atom_meta[i].atom_number))
//        {
//            if (setup_params.key_atoms.contains(atom_meta[i].residue_name + " " + atom_meta[i].name))
//                key_atom_id = atom_meta[i].atom_number;

//            if (atom_meta[i].molecule_number == molecule_id)
//                lipid.push_back(frame.atom_coordinates[i]);
//            else
//            {
//                int count = 0;
//                float z0 = lipid[0].z();
//                for (unsigned int i = 1; i <= lipid.size(); i++)
//                {
//                    if (lipid[i].z() > z0)
//                        count++;
//                    else
//                        count--;
//                }
//                if (count > 0)
//                    leaflets["up"].push_back(key_atom_id);
//                else
//                    leaflets["down"].push_back(key_atom_id);
//                lipid.clear();
//                lipid.push_back(frame.atom_coordinates[i]);
//                molecule_id = atom_meta[i].molecule_number;
//            }
//        }
//    }
//    return leaflets;
//}
